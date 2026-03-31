#include "Database.h"

#include <cctype>
#include <format>
#include <fstream>
#include <utility>


std::string Database::parseStringField(std::istringstream& ss,
                                      const std::string& field_name,
                                      size_t line_number,
                                      char delimiter) {
    std::string field;
    if (!std::getline(ss, field, delimiter)) {
        throw Exception{
            PARSE_ERR_CODE,
            std::format("Missing field <{}> on line <{}>", field_name, line_number)
        };
    }
    if (field.empty()) {
        throw Exception{
            PARSE_ERR_CODE,
            std::format("Empty string in field <{}> on line <{}>", field_name, line_number)
        };
    }
    return field;
}

int Database::parseIntegerValue(const std::string& field,
                                const std::string& field_name,
                                size_t line_number,
                                int min_val,
                                int max_val) {
    int value;
    size_t pos = 0;

    try {
        value = std::stoi(field, &pos);
    } catch (const std::invalid_argument&) {
        throw Exception{
            PARSE_ERR_CODE,
            std::format("Invalid integer <{}> in field <{}> on line <{}>", field, field_name, line_number)
        };
    } catch (const std::out_of_range&) {
        throw Exception{
            PARSE_ERR_CODE,
            std::format("Overflow integer <{}> in field <{}> on line <{}>", field, field_name, line_number)
        };
    }

    if (pos < field.length()) {
        throw Exception{
            PARSE_ERR_CODE,
            std::format("Malformed integer <{}> in field <{}> on line <{}>", field, field_name, line_number)
        };
    }

    if (value < min_val || value > max_val) {
        throw Exception{
            PARSE_ERR_CODE,
            std::format("Integer <{}> out of range <{}, {}> in field <{}> on line <{}>",
                        value, min_val, max_val, field_name, line_number)
        };
    }

    return value;
}

int Database::parseIntegerField(std::istringstream& ss,
                                const std::string& field_name,
                                size_t line_number,
                                int min_val,
                                int max_val,
                                char delimiter) {
    std::string field = parseStringField(ss, field_name, line_number, delimiter);
    return parseIntegerValue(field, field_name, line_number, min_val, max_val);
}

std::optional<int> Database::parseOptionalIntegerField(std::istringstream& ss,
                                                       const std::string& field_name,
                                                       size_t line_number,
                                                       int min_val,
                                                       int max_val,
                                                       char delimiter) {
    std::string field;
    if (!std::getline(ss, field, delimiter)) {
        return std::nullopt;
    }
    if (field.empty()) {
        return std::nullopt;
    }
    return parseIntegerValue(field, field_name, line_number, min_val, max_val);
}

bool Database::parseBool01Field(std::istringstream& ss,
                                const std::string& field_name,
                                size_t line_number,
                                char delimiter) {
    int v = parseIntegerField(ss, field_name, line_number, min_watched, max_watched, delimiter);
    return v == 1;
}


Type Database::parseTypeField(std::istringstream& ss, size_t line_number, char delimiter) {
    std::string field = parseStringField(ss, FIELD_TYPE_DB, line_number, delimiter);
    if (field == MOVIE_TYPE_DB) {
        return Type::MOVIE;
    }
    if (field == SERIES_TYPE_DB) {
        return Type::SERIES;
    }
    throw Exception{
        PARSE_ERR_CODE,
        std::format("Invalid type selector <{}> in field <{}> on line <{}>", field, FIELD_TYPE_DB, line_number)
    };
}


std::set<Actor> Database::parseActorField(std::istringstream& ss,
                                         const std::string& field_name,
                                         size_t line_number,
                                         char delimiter) {
    std::string actors_field;
    std::set<Actor> actors;

    if (std::getline(ss, actors_field, delimiter)) {
        if (!actors_field.empty()) {
            std::istringstream as(actors_field);
            std::string actorToken;

            while (std::getline(as, actorToken, delimiterForActors)) {
                if (actorToken.empty()) {
                    continue;
                }

                std::istringstream actor_stream(actorToken);
                Actor actor;

                try {
                    actor_stream >> actor;
                } catch (Exception& e) {
                    e.text = std::format("{} in actor <{}> on line <{}>", e.text, actorToken, line_number);
                    throw;
                }

                actors.insert(std::move(actor));
            }
        }
    }

    return actors;
}

static bool starts_with(const std::string& s, char c) {
    return !s.empty() && s[0] == c;
}

std::vector<Episode> Database::parseEpisodesField(std::istringstream& ss,
                                                  const std::string& field_name,
                                                  size_t line_number,
                                                  char delimiter) {
    std::string eps_field;
    std::vector<Episode> episodes;

    if (!std::getline(ss, eps_field, delimiter)) {
        return episodes;
    }

    if (eps_field.empty()) {
        return episodes;
    }

    std::istringstream es(eps_field);
    std::string token;

    while (std::getline(es, token, delimiterForEpisodes)) {
        if (token.empty()) {
            continue;
        }

        std::string part0;
        std::string part1;
        std::string part2;

        std::istringstream ts(token);
        if (!std::getline(ts, part0, EP_TOKEN_SEP) ||
            !std::getline(ts, part1, EP_TOKEN_SEP) ||
            !std::getline(ts, part2, EP_TOKEN_SEP)) {
            throw Exception{
                PARSE_ERR_CODE,
                std::format("Invalid episode token <{}> in field <{}> on line <{}>", token, field_name, line_number)
            };
        }

        if (!starts_with(part0, 'S')) {
            throw Exception{
                PARSE_ERR_CODE,
                std::format("Invalid episode token <{}> (missing 'S') in field <{}> on line <{}>",
                            token, field_name, line_number)
            };
        }

        size_t epos = part0.find('E');
        if (epos == std::string::npos || epos <= 1 || epos + 1 >= part0.size()) {
            throw Exception{
                PARSE_ERR_CODE,
                std::format("Invalid episode token <{}> (missing 'E') in field <{}> on line <{}>",
                            token, field_name, line_number)
            };
        }

        std::string season_str = part0.substr(1, epos - 1);
        std::string epno_str = part0.substr(epos + 1);

        int season = parseIntegerValue(season_str, "season", line_number, MIN_SEASON, MAX_SEASON);
        int epno = parseIntegerValue(epno_str, "episode", line_number, MIN_EPISODE_NO, MAX_EPISODE_NO);

        if (part1.empty()) {
            throw Exception{
                PARSE_ERR_CODE,
                std::format("Empty episode name in token <{}> in field <{}> on line <{}>", token, field_name, line_number)
            };
        }

        int watchedInt = parseIntegerValue(part2, "watched", line_number, 0, 1);
        bool watched = watchedInt == 1;

        episodes.emplace_back(season, epno, std::move(part1), watched);
    }

    return episodes;
}

void Database::import(const std::string& filename, database_t& database) {
    std::ifstream file;
    file.open(filename);

    if (!file.good()) {
        throw Exception{
            INPUT_ERR_CODE,
            std::format("Unable to open input file <{}>", filename)
        };
    }

    import(file, database);
    file.close();
}

void Database::handleMovie(std::istringstream& ss,
                           int id,
                           std::string name,
                           int year,
                           std::string genre,
                           int rating,
                           bool watched,
                           std::set<Actor> actors,
                           size_t line_number,
                           database_t& database) {
    std::optional<int> length = parseOptionalIntegerField(ss, FIELD_LENGTH_DB, line_number,
                                                         min_length, max_length, delimiterForFields);

    database.emplace_back(std::make_shared<Movie>(id,
                                                  std::move(name),
                                                  year,
                                                  std::move(genre),
                                                  rating,
                                                  watched,
                                                  std::move(actors),
                                                  length));
}

void Database::handleSeries(std::istringstream& ss,
                            int id,
                            std::string name,
                            int year,
                            std::string genre,
                            int rating,
                            bool watched,
                            std::set<Actor> actors,
                            size_t line_number,
                            database_t& database) {
    std::vector<Episode> episodes = parseEpisodesField(ss, FIELD_EPISODES_DB, line_number, delimiterForFields);

    database.emplace_back(std::make_shared<Series>(id,
                                                   std::move(name),
                                                   year,
                                                   std::move(genre),
                                                   rating,
                                                   watched,
                                                   std::move(actors),
                                                   std::move(episodes)));
}

void Database::import(std::istream& stream, database_t& database) {
    std::string line;
    size_t lineNumber = 0;

    while (std::getline(stream, line)) {
        ++lineNumber;
        if (line.empty()) {
            continue;
        }

        std::istringstream ss(line);

        Type type = parseTypeField(ss, lineNumber, delimiterForFields);

        int id = parseIntegerField(ss, FIELD_ID_DB, lineNumber, min_id, max_id, delimiterForFields);
        std::string name = parseStringField(ss, FIELD_NAME_DB, lineNumber, delimiterForFields);
        int year = parseIntegerField(ss, FIELD_YEAR_DB, lineNumber, min_year, max_year, delimiterForFields);
        std::string genre = parseStringField(ss, FIELD_GENRE_DB, lineNumber, delimiterForFields);
        int rating = parseIntegerField(ss, FIELD_RATING_DB, lineNumber, min_rate, max_rate, delimiterForFields);
        bool watched = parseBool01Field(ss, FIELD_WATCHED_DB, lineNumber, delimiterForFields);
        std::set<Actor> actors = parseActorField(ss, FIELD_ACTORS_DB, lineNumber, delimiterForFields);

        if (type == Type::MOVIE) {
            handleMovie(ss, id, std::move(name), year, std::move(genre), rating, watched, std::move(actors), lineNumber, database);
        } else {
            handleSeries(ss, id, std::move(name), year, std::move(genre), rating, watched, std::move(actors), lineNumber, database);
        }
    }
}


void Database::writeActors(std::ostream& stream, const std::set<Actor>& actors) {
    bool first = true;
    for (const Actor& a : actors) {
        if (!first) {
            stream << delimiterForActors;
        }
    
        stream << a.name() << ' ' << a.surname() << ' ' << a.year();
        first = false;
    }
}

void Database::writeEpisodes(std::ostream& stream, const std::vector<Episode>& episodes) {
    bool first = true;
    for (const Episode& ep : episodes) {
        if (!first) {
            stream << delimiterForEpisodes;
        }
        stream << 'S' << ep.season() << 'E' << ep.number()
               << EP_TOKEN_SEP << ep.name()
               << EP_TOKEN_SEP << (ep.watched() ? 1 : 0);
        first = false;
    }
}


void Database::export_to(const std::string& filename, const database_t& database) {
    std::ofstream file;
    file.open(filename);

    if (!file.good()) {
        throw Exception{
            INPUT_ERR_CODE,
            std::format("Unable to open output file <{}>", filename)
        };
    }

    export_to(file, database);
    file.close();
}

void Database::export_to(std::ostream& stream, const database_t& database) {
    for (const auto& title : database) {
        if (!title) {
            continue;
        }

        if (title->type() == Type::MOVIE) {
            stream << MOVIE_TYPE_DB;
        } else {
            stream << SERIES_TYPE_DB;
        }

        stream << delimiterForFields << title->id()
               << delimiterForFields << title->name()
               << delimiterForFields << title->year()
               << delimiterForFields << title->genre()
               << delimiterForFields << title->rating()
               << delimiterForFields << (title->watched() ? 1 : 0)
               << delimiterForFields;
        
        writeActors(stream, title->actors());

        if (title->type() == Type::MOVIE) {
            auto movie_ptr = std::dynamic_pointer_cast<Movie>(title);
            stream << delimiterForFields;
            if (movie_ptr && movie_ptr->length()) {
                stream << *movie_ptr->length();
            }
        } else {
            auto series_ptr = std::dynamic_pointer_cast<Series>(title);
            stream << delimiterForFields;
            if (series_ptr) {
                writeEpisodes(stream, series_ptr->episodes());
            }
        }

        stream << '\n';
    }
}
