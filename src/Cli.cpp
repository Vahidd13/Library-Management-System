#include "Cli.h"

#include <cctype>
#include <limits>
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

std::optional<int> read_optional_int(std::istream& in,
                                     std::ostream& out,
                                     const std::string& prompt) {
    out << prompt;
    std::string line;
    std::getline(in, line);

    if (line.empty()) {
        return std::nullopt;
    }

    try {
        size_t pos = 0;
        int value = std::stoi(line, &pos);

        if (pos != line.size()) {
            throw std::invalid_argument("malformed integer");
        }

        return value;
    } catch (...) {
        throw Exception{PARSE_ERR_CODE, "Invalid integer input"};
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
    int year = read_int(in, out, "Year: ");
    std::string genre = read_line(in, out, "Genre: ");
    int rating = read_int(in, out, "Rating (0..100): ");
    bool watched = read_bool01(in, out, "Watched (0/1): ");

    std::set<Actor> actors = read_actors(in, out);

    out << "Length in minutes (empty = unknown): ";
    std::string lenLine;
    std::getline(in, lenLine);

    std::optional<int> length;
    if (!lenLine.empty()) {
        try {
            size_t pos = 0;
            int value = std::stoi(lenLine, &pos);

            if (pos != lenLine.size()) {
                throw std::invalid_argument("malformed length");
            }

            length = value;
        } catch (...) {
            throw Exception{PARSE_ERR_CODE, "Invalid length input"};
        }
    }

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
    int year = read_int(in, out, "Year: ");
    std::string genre = read_line(in, out, "Genre: ");
    int rating = read_int(in, out, "Rating (0..100): ");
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
    int id = read_int(in, out, "Remove id: ");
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
    int id = read_int(in, out, "Title id: ");
    bool watched = read_bool01(in, out, "Watched (0/1): ");

    library.set_watched(id, watched);

    out << "Updated.\n";
}

void Cli::action_mark_episode(Library& library,
                              std::istream& in,
                              std::ostream& out) {
    int id = read_int(in, out, "Series id: ");
    int season = read_int(in, out, "Season: ");
    int epno = read_int(in, out, "Episode number: ");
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
    int id = read_int(in, out, "Title id to edit: ");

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
        std::optional<int> newYear = read_optional_int(in, out, "New year: ");
        if (newYear.has_value()) {
            t->set_year(*newYear);
        }

        out << "Current genre: " << t->genre() << '\n';
        std::string newGenre = read_optional_line(in, out, "New genre: ");
        if (!newGenre.empty()) {
            t->set_genre(newGenre);
        }

        out << "Current rating: " << t->rating() << '\n';
        std::optional<int> newRating = read_optional_int(in, out, "New rating (0..100): ");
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

    int choice = read_int(in, out, "Filter choice: ");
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
            int year = read_int(in, out, "Minimum year: ");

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
            int rating = read_int(in, out, "Minimum rating: ");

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

        int value;
        if (in >> value) {
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        if (in.eof()) {
            throw Exception{PARSE_ERR_CODE, "Unexpected end of input"};
        }

        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        out << "Invalid integer. Try again.\n";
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
    int count = read_int(in, out, "Actors: enter count (0 = none): ");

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

        actors.insert(std::move(actor));
    }

    return actors;
}

std::vector<Episode> Cli::read_episodes(std::istream& in,
                                        std::ostream& out) {
    int seasonsCount = read_int(in, out, "Seasons count (0 = none): ");

    if (seasonsCount < 0) {
        throw Exception{PARSE_ERR_CODE, "Season count cannot be negative"};
    }

    std::vector<Episode> episodes;

    for (int season = 1; season <= seasonsCount; ++season) {
        out << "\n--- Season " << season << " ---\n";

        int episodeCount = read_int(in, out, "Episodes in this season: ");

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
