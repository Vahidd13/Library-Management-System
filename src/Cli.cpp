#include "Cli.h"

#include <cctype>
#include <format>
#include <optional>
#include <sstream>
#include <stdexcept>

#include "Database.h"
#include "Movie.h"
#include "Series.h"

namespace {

std::string read_optional_line(std::istream& in,
                               std::ostream& out,
                               const std::string& prompt) {
    out << prompt;
    std::string s;
    std::getline(in, s);
    return s;
}

int parse_int_strict(const std::string& line, const std::string& field_name) {
    try {
        size_t pos = 0;
        int value = std::stoi(line, &pos);

        if (pos != line.size()) {
            throw std::invalid_argument("malformed integer");
        }

        return value;
    } catch (const std::invalid_argument&) {
        throw Exception{PARSE_ERR_CODE, std::format("Invalid integer in field <{}>", field_name)};
    } catch (const std::out_of_range&) {
        throw Exception{PARSE_ERR_CODE, std::format("Overflow integer in field <{}>", field_name)};
    }
}

void check_range(int value,
                 int min_value,
                 int max_value,
                 const std::string& field_name) {
    if (value < min_value || value > max_value) {
        throw Exception{
            PARSE_ERR_CODE,
            std::format("Integer <{}> out of range <{}, {}> in field <{}>",
                        value, min_value, max_value, field_name)
        };
    }
}

int read_int_range(std::istream& in,
                   std::ostream& out,
                   const std::string& prompt,
                   const std::string& field_name,
                   int min_value,
                   int max_value) {
    while (true) {
        out << prompt;

        std::string line;
        std::getline(in, line);

        if (in.eof() && line.empty()) {
            throw Exception{PARSE_ERR_CODE, "Unexpected end of input"};
        }

        try {
            int value = parse_int_strict(line, field_name);
            check_range(value, min_value, max_value, field_name);
            return value;
        } catch (const Exception& e) {
            out << e.text << ". Try again.\n";
        }
    }
}

std::optional<int> read_optional_int_range(std::istream& in,
                                           std::ostream& out,
                                           const std::string& prompt,
                                           const std::string& field_name,
                                           int min_value,
                                           int max_value) {
    while (true) {
        out << prompt;

        std::string line;
        std::getline(in, line);

        if (in.eof() && line.empty()) {
            throw Exception{PARSE_ERR_CODE, "Unexpected end of input"};
        }

        if (line.empty()) {
            return std::nullopt;
        }

        try {
            int value = parse_int_strict(line, field_name);
            check_range(value, min_value, max_value, field_name);
            return value;
        } catch (const Exception& e) {
            out << e.text << ". Try again.\n";
        }
    }
}

std::optional<bool> read_optional_bool01(std::istream& in,
                                         std::ostream& out,
                                         const std::string& prompt) {
    out << prompt;
    std::string line;
    std::getline(in, line);

    if (line.empty()) {
        return std::nullopt;
    }

    if (line == "0") {
        return false;
    }

    if (line == "1") {
        return true;
    }

    throw Exception{PARSE_ERR_CODE, "Invalid boolean input"};
}

std::string to_lower(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }

    return s;
}

} // namespace

void Cli::run(Library& library, std::istream& in, std::ostream& out) {
    bool running = true;

    while (running) {
        print_menu(out);

        int choice = read_int(in, out, "Choice: ");
        if (choice == 0) {
            running = false;
            continue;
        }

        try {
            handle_choice(choice, library, in, out);
        } catch (const Exception& e) {
            out << "Error (" << e.code << "): " << e.text << '\n';
        }
    }
}

void Cli::print_menu(std::ostream& out) {
    out << "\n=== Movie & Series Library Manager ===\n"
        << "1) List library\n"
        << "2) Add movie\n"
        << "3) Add series\n"
        << "4) Remove by id\n"
        << "5) Search by name (contains)\n"
        << "6) Mark title watched/unwatched\n"
        << "7) Mark series episode watched/unwatched\n"
        << "8) Load from file\n"
        << "9) Save to file\n"
        << "10) Edit title\n"
        << "11) Filter library\n"
        << "0) Exit\n";
}

void Cli::handle_choice(int choice,
                        Library& library,
                        std::istream& in,
                        std::ostream& out) {
    switch (choice) {
        case 1:
            action_list(library, out);
            break;
        case 2:
            action_add_movie(library, in, out);
            break;
        case 3:
            action_add_series(library, in, out);
            break;
        case 4:
            action_remove(library, in, out);
            break;
        case 5:
            action_search(library, in, out);
            break;
        case 6:
            action_mark_watched(library, in, out);
            break;
        case 7:
            action_mark_episode(library, in, out);
            break;
        case 8:
            action_load(library, in, out);
            break;
        case 9:
            action_save(library, in, out);
            break;
        case 10:
            action_edit(library, in, out);
            break;
        case 11:
            action_filter(library, in, out);
            break;
        default:
            out << "Unknown choice.\n";
            break;
    }
}

void Cli::action_list(const Library& library, std::ostream& out) {
    const auto& db = library.data();

    if (db.empty()) {
        out << "(library is empty)\n";
        return;
    }

    for (const auto& t : db) {
        if (!t) {
            continue;
        }

        t->print_json(out);
        out << '\n';
    }
}

void Cli::action_add_movie(Library& library,
                           std::istream& in,
                           std::ostream& out) {
    std::string name = read_line(in, out, "Name: ");
    int year = read_int_range(in, out, "Year: ", FIELD_YEAR_DB, min_year, max_year);
    std::string genre = read_line(in, out, "Genre: ");
    int rating = read_int_range(in, out, "Rating (0..100): ", FIELD_RATING_DB, min_rate, max_rate);
    bool watched = read_bool01(in, out, "Watched (0/1): ");

    std::set<Actor> actors = read_actors(in, out);

    std::optional<int> length = read_optional_int_range(in,
                                                           out,
                                                           "Length in minutes (empty = unknown): ",
                                                           FIELD_LENGTH_DB,
                                                           min_length,
                                                           max_length);

    int id = library.add_movie(std::move(name),
                               year,
                               std::move(genre),
                               rating,
                               watched,
                               std::move(actors),
                               length);

    out << "Movie added with id " << id << ".\n";
}

void Cli::action_add_series(Library& library,
                            std::istream& in,
                            std::ostream& out) {
    std::string name = read_line(in, out, "Name: ");
    int year = read_int_range(in, out, "Year: ", FIELD_YEAR_DB, min_year, max_year);
    std::string genre = read_line(in, out, "Genre: ");
    int rating = read_int_range(in, out, "Rating (0..100): ", FIELD_RATING_DB, min_rate, max_rate);
    bool watched = read_bool01(in, out, "Watched (0/1): ");

    std::set<Actor> actors = read_actors(in, out);
    std::vector<Episode> episodes = read_episodes(in, out);

    int id = library.add_series(std::move(name),
                                year,
                                std::move(genre),
                                rating,
                                watched,
                                std::move(actors),
                                std::move(episodes));

    out << "Series added with id " << id << ".\n";
}

void Cli::action_remove(Library& library,
                        std::istream& in,
                        std::ostream& out) {
    int id = read_int_range(in, out, "Remove id: ", FIELD_ID_DB, min_id, max_id);
    bool ok = library.remove_by_id(id);

    out << (ok ? "Removed.\n" : "Not found.\n");
}

void Cli::action_search(Library& library,
                        std::istream& in,
                        std::ostream& out) {
    std::string text = read_line(in, out, "Search text: ");
    auto results = library.find_name_contains(text);

    if (results.empty()) {
        out << "(no matches)\n";
        return;
    }

    for (const auto& t : results) {
        if (!t) {
            continue;
        }

        t->print_json(out);
        out << '\n';
    }
}

void Cli::action_mark_watched(Library& library,
                              std::istream& in,
                              std::ostream& out) {
    int id = read_int_range(in, out, "Title id: ", FIELD_ID_DB, min_id, max_id);
    bool watched = read_bool01(in, out, "Watched (0/1): ");

    library.set_watched(id, watched);

    out << "Updated.\n";
}

void Cli::action_mark_episode(Library& library,
                              std::istream& in,
                              std::ostream& out) {
    int id = read_int_range(in, out, "Series id: ", FIELD_ID_DB, min_id, max_id);
    int season = read_int_range(in, out, "Season: ", EPISODE_SEASON, MIN_SEASON, MAX_SEASON);
    int epno = read_int_range(in, out, "Episode number: ", EPISODE_NUMBER, MIN_EPISODE_NO, MAX_EPISODE_NO);
    bool watched = read_bool01(in, out, "Watched (0/1): ");

    bool ok = library.mark_episode_watched(id, season, epno, watched);

    out << (ok ? "Updated.\n" : "Episode not found.\n");
}

void Cli::action_load(Library& library,
                      std::istream& in,
                      std::ostream& out) {
    std::string filename = read_line(in, out, "Filename to load: ");

    library.data().clear();
    Database::import(filename, library.data());
    library.rebuild_next_id();

    out << "Loaded.\n";
}

void Cli::action_save(const Library& library,
                      std::istream& in,
                      std::ostream& out) {
    std::string filename = read_line(in, out, "Filename to save: ");

    Database::export_to(filename, library.data());

    out << "Saved.\n";
}

void Cli::action_edit(Library& library,
                      std::istream& in,
                      std::ostream& out) {
    int id = read_int_range(in, out, "Title id to edit: ", FIELD_ID_DB, min_id, max_id);

    auto& db = library.data();

    for (auto& t : db) {
        if (!t) {
            continue;
        }

        if (t->id() != id) {
            continue;
        }

        out << "\nEditing title with id " << id << ".\n"
            << "Press Enter to keep the current value.\n";

        out << "Current name: " << t->name() << '\n';
        std::string newName = read_optional_line(in, out, "New name: ");
        if (!newName.empty()) {
            t->set_name(newName);
        }

        out << "Current year: " << t->year() << '\n';
        std::optional<int> newYear = read_optional_int_range(in, out, "New year: ", FIELD_YEAR_DB, min_year, max_year);
        if (newYear.has_value()) {
            t->set_year(*newYear);
        }

        out << "Current genre: " << t->genre() << '\n';
        std::string newGenre = read_optional_line(in, out, "New genre: ");
        if (!newGenre.empty()) {
            t->set_genre(newGenre);
        }

        out << "Current rating: " << t->rating() << '\n';
        std::optional<int> newRating = read_optional_int_range(in, out, "New rating (0..100): ", FIELD_RATING_DB, min_rate, max_rate);
        if (newRating.has_value()) {
            t->set_rating(*newRating);
        }

        out << "Current watched: " << (t->watched() ? 1 : 0) << '\n';
        std::optional<bool> newWatched = read_optional_bool01(in, out, "Watched (0/1): ");
        if (newWatched.has_value()) {
            t->set_watched(*newWatched);
        }

        std::optional<bool> editActors = read_optional_bool01(in, out, "Edit actors? (0/1): ");
        if (editActors.has_value() && *editActors) {
            t->set_actors(read_actors(in, out));
        }

        if (dynamic_cast<Movie*>(t.get()) != nullptr) {
            out << "Note: this title is a movie.\n";
        } else if (dynamic_cast<Series*>(t.get()) != nullptr) {
            out << "Note: this title is a series.\n";
        }

        out << "Title updated.\n";
        return;
    }

    out << "Not found.\n";
}

void Cli::action_filter(const Library& library,
                        std::istream& in,
                        std::ostream& out) {
    out << "\nFilter by:\n"
        << "1) Watched status\n"
        << "2) Genre\n"
        << "3) Minimum year\n"
        << "4) Minimum rating\n"
        << "5) Type (movie/series)\n";

    int choice = read_int_range(in, out, "Filter choice: ", "filter choice", 1, 5);
    const auto& db = library.data();

    bool found = false;

    switch (choice) {
        case 1: {
            bool watched = read_bool01(in, out, "Watched (0/1): ");

            for (const auto& t : db) {
                if (t && t->watched() == watched) {
                    t->print_json(out);
                    out << '\n';
                    found = true;
                }
            }

            break;
        }

        case 2: {
            std::string genre = read_line(in, out, "Genre: ");

            for (const auto& t : db) {
                if (t && t->genre() == genre) {
                    t->print_json(out);
                    out << '\n';
                    found = true;
                }
            }

            break;
        }

        case 3: {
            int year = read_int_range(in, out, "Minimum year: ", FIELD_YEAR_DB, min_year, max_year);

            for (const auto& t : db) {
                if (t && t->year() >= year) {
                    t->print_json(out);
                    out << '\n';
                    found = true;
                }
            }

            break;
        }

        case 4: {
            int rating = read_int_range(in, out, "Minimum rating: ", FIELD_RATING_DB, min_rate, max_rate);

            for (const auto& t : db) {
                if (t && t->rating() >= rating) {
                    t->print_json(out);
                    out << '\n';
                    found = true;
                }
            }

            break;
        }

        case 5: {
            std::string type = to_lower(read_line(in, out, "Type (movie/series): "));

            if (type != "movie" && type != "series") {
                out << "Unknown type.\n";
                return;
            }

            for (const auto& t : db) {
                if (!t) {
                    continue;
                }

                bool isMovie = dynamic_cast<Movie*>(t.get()) != nullptr;
                bool isSeries = dynamic_cast<Series*>(t.get()) != nullptr;

                if ((type == "movie" && isMovie) ||
                    (type == "series" && isSeries)) {
                    t->print_json(out);
                    out << '\n';
                    found = true;
                }
            }

            break;
        }

        default:
            out << "Unknown filter.\n";
            return;
    }

    if (!found) {
        out << "(no matches)\n";
    }
}

int Cli::read_int(std::istream& in,
                  std::ostream& out,
                  const std::string& prompt) {
    while (true) {
        out << prompt;

        std::string line;
        std::getline(in, line);

        if (in.eof() && line.empty()) {
            throw Exception{PARSE_ERR_CODE, "Unexpected end of input"};
        }

        try {
            return parse_int_strict(line, "integer");
        } catch (const Exception&) {
            out << "Invalid integer. Try again.\n";
        }
    }
}

std::string Cli::read_line(std::istream& in,
                           std::ostream& out,
                           const std::string& prompt) {
    while (true) {
        out << prompt;

        std::string s;
        std::getline(in, s);

        if (!s.empty()) {
            return s;
        }

        if (in.eof()) {
            throw Exception{PARSE_ERR_CODE, "Unexpected end of input"};
        }

        out << "Empty input. ";
    }
}

bool Cli::read_bool01(std::istream& in,
                      std::ostream& out,
                      const std::string& prompt) {
    while (true) {
        int value = read_int(in, out, prompt);

        if (value == 0) {
            return false;
        }

        if (value == 1) {
            return true;
        }

        out << "Please enter 0 or 1.\n";
    }
}

std::set<Actor> Cli::read_actors(std::istream& in,
                                 std::ostream& out) {
    int count = read_int_range(in, out, "Actors: enter count (0 = none): ", "actor count", 0, 1000);

    if (count < 0) {
        throw Exception{PARSE_ERR_CODE, "Actor count cannot be negative"};
    }

    std::set<Actor> actors;

    for (int i = 0; i < count; ++i) {
        out << "Actor #" << (i + 1) << " (format: Name Surname Year): ";

        std::string line;
        std::getline(in, line);

        while (line.empty()) {
            out << "Empty input. Actor #" << (i + 1)
                << " (format: Name Surname Year): ";
            std::getline(in, line);
        }

        std::istringstream ss(line);
        Actor actor;
        ss >> actor;

        std::string extra;
        if (ss >> extra) {
            throw Exception{PARSE_ERR_CODE, "Too many fields in actor input"};
        }

        actors.insert(std::move(actor));
    }

    return actors;
}

std::vector<Episode> Cli::read_episodes(std::istream& in,
                                        std::ostream& out) {
    int seasonsCount = read_int_range(in, out, "Seasons count (0 = none): ", "seasons count", 0, MAX_SEASON);

    if (seasonsCount < 0) {
        throw Exception{PARSE_ERR_CODE, "Season count cannot be negative"};
    }

    std::vector<Episode> episodes;

    for (int season = 1; season <= seasonsCount; ++season) {
        out << "\n--- Season " << season << " ---\n";

        int episodeCount = read_int_range(in, out, "Episodes in this season: ", "episode count", 0, MAX_EPISODE_NO);

        if (episodeCount < 0) {
            throw Exception{PARSE_ERR_CODE, "Episode count cannot be negative"};
        }

        for (int episodeNumber = 1; episodeNumber <= episodeCount; ++episodeNumber) {
            out << "Episode " << episodeNumber << " name: ";

            std::string name;
            std::getline(in, name);

            while (name.empty()) {
                out << "Empty input. Episode " << episodeNumber << " name: ";
                std::getline(in, name);
            }

            bool watched = read_bool01(in, out, "Watched (0/1): ");

            episodes.emplace_back(season,
                                  episodeNumber,
                                  std::move(name),
                                  watched);
        }
    }

    return episodes;
}
