#ifndef DATABASE_H_
#define DATABASE_H_

#include <iostream>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "Actor.h"
#include "Episode.h"
#include "Exception.h"
#include "Movie.h"
#include "Series.h"
#include "Storage.h"

/**
 * @brief Delimiter used between top-level fields in one database record.
 */
constexpr char delimiterForFields = ';';

/**
 * @brief Delimiter used between actor entries inside the actors field.
 */
constexpr char delimiterForActors = ',';

/**
 * @brief Delimiter used between episode entries inside the episodes field.
 */
constexpr char delimiterForEpisodes = ',';

/**
 * @brief Minimum allowed identifier value.
 */
constexpr int min_id = 1;

/**
 * @brief Maximum allowed identifier value.
 */
constexpr int max_id = 1000000000;

/**
 * @brief Minimum allowed year value.
 */
constexpr int min_year = 1900;

/**
 * @brief Maximum allowed year value.
 */
constexpr int max_year = 2026;

/**
 * @brief Minimum allowed rating value.
 */
constexpr int min_rate = 0;

/**
 * @brief Maximum allowed rating value.
 */
constexpr int max_rate = 100;

/**
 * @brief Minimum allowed movie length value.
 */
constexpr int min_length = 0;

/**
 * @brief Maximum allowed movie length value.
 */
constexpr int max_length = 300;

/**
 * @brief Minimum numeric value accepted for watched flag.
 */
constexpr int min_watched = 0;

/**
 * @brief Maximum numeric value accepted for watched flag.
 */
constexpr int max_watched = 1;

/**
 * @brief Field name for identifier.
 */
constexpr char FIELD_ID_DB[] = "id";

/**
 * @brief Field name for title type.
 */
constexpr char FIELD_TYPE_DB[] = "type";

/**
 * @brief Field name for title name.
 */
constexpr char FIELD_NAME_DB[] = "name";

/**
 * @brief Field name for release year.
 */
constexpr char FIELD_YEAR_DB[] = "year";

/**
 * @brief Field name for genre.
 */
constexpr char FIELD_GENRE_DB[] = "genre";

/**
 * @brief Field name for rating.
 */
constexpr char FIELD_RATING_DB[] = "rating";

/**
 * @brief Field name for watched flag.
 */
constexpr char FIELD_WATCHED_DB[] = "watched";

/**
 * @brief Field name for actors list.
 */
constexpr char FIELD_ACTORS_DB[] = "actors";

/**
 * @brief Field name for movie length.
 */
constexpr char FIELD_LENGTH_DB[] = "length";

/**
 * @brief Field name for episodes list.
 */
constexpr char FIELD_EPISODES_DB[] = "episodes";

/**
 * @brief Text representation of movie type in the database file.
 */
constexpr char MOVIE_TYPE_DB[] = "MOVIE";

/**
 * @brief Text representation of series type in the database file.
 */
constexpr char SERIES_TYPE_DB[] = "SERIES";

/**
 * @brief Separator used inside a serialized episode token.
 */
constexpr char EP_TOKEN_SEP = '|';

/**
 * @brief Provides functions for importing and exporting the title database.
 *
 * This class contains only static helper methods. It reads database records
 * from input streams or files, validates field values, creates Movie or Series
 * objects, and writes stored titles back to output streams or files.
 */
class Database {
public:
    /**
     * @brief Imports database records from a file.
     * @param filename Path to the input file.
     * @param database Target database container where parsed titles are stored.
     */
    static void import(const std::string& filename, database_t& database);

    /**
     * @brief Imports database records from an input stream.
     * @param stream Input stream containing serialized database records.
     * @param database Target database container where parsed titles are stored.
     */
    static void import(std::istream& stream, database_t& database);

    /**
     * @brief Exports database records to a file.
     * @param filename Path to the output file.
     * @param database Source database container to serialize.
     */
    static void export_to(const std::string& filename, const database_t& database);

    /**
     * @brief Exports database records to an output stream.
     * @param stream Output stream that receives serialized database records.
     * @param database Source database container to serialize.
     */
    static void export_to(std::ostream& stream, const database_t& database);

private:
    /**
     * @brief Parses a string field from a stream up to a delimiter.
     * @param ss Input string stream for one record.
     * @param field_name Logical name of the parsed field.
     * @param line_number Line number of the processed record.
     * @param delimiter Delimiter marking the end of the field.
     * @return Parsed field value as string.
     */
    static std::string parseStringField(std::istringstream& ss,
                                        const std::string& field_name,
                                        size_t line_number,
                                        char delimiter);

    /**
     * @brief Parses and validates an integer value from a string.
     * @param field Raw field text.
     * @param field_name Logical name of the parsed field.
     * @param line_number Line number of the processed record.
     * @param min_val Minimum accepted value.
     * @param max_val Maximum accepted value.
     * @return Parsed integer value.
     */
    static int parseIntegerValue(const std::string& field,
                                 const std::string& field_name,
                                 size_t line_number,
                                 int min_val,
                                 int max_val);

    /**
     * @brief Parses and validates an integer field from a stream.
     * @param ss Input string stream for one record.
     * @param field_name Logical name of the parsed field.
     * @param line_number Line number of the processed record.
     * @param min_val Minimum accepted value.
     * @param max_val Maximum accepted value.
     * @param delimiter Delimiter marking the end of the field.
     * @return Parsed integer value.
     */
    static int parseIntegerField(std::istringstream& ss,
                                 const std::string& field_name,
                                 size_t line_number,
                                 int min_val,
                                 int max_val,
                                 char delimiter);

    /**
     * @brief Parses an optional integer field from a stream.
     * @param ss Input string stream for one record.
     * @param field_name Logical name of the parsed field.
     * @param line_number Line number of the processed record.
     * @param min_val Minimum accepted value.
     * @param max_val Maximum accepted value.
     * @param delimiter Delimiter marking the end of the field.
     * @return Parsed integer value or empty optional if the field is absent.
     */
    static std::optional<int> parseOptionalIntegerField(std::istringstream& ss,
                                                        const std::string& field_name,
                                                        size_t line_number,
                                                        int min_val,
                                                        int max_val,
                                                        char delimiter);

    /**
     * @brief Parses a boolean field stored as 0 or 1.
     * @param ss Input string stream for one record.
     * @param field_name Logical name of the parsed field.
     * @param line_number Line number of the processed record.
     * @param delimiter Delimiter marking the end of the field.
     * @return Parsed boolean value.
     */
    static bool parseBool01Field(std::istringstream& ss,
                                 const std::string& field_name,
                                 size_t line_number,
                                 char delimiter);

    /**
     * @brief Parses the actor list field.
     * @param ss Input string stream for one record.
     * @param field_name Logical name of the parsed field.
     * @param line_number Line number of the processed record.
     * @param delimiter Delimiter marking the end of the field.
     * @return Parsed set of actors.
     */
    static std::set<Actor> parseActorField(std::istringstream& ss,
                                           const std::string& field_name,
                                           size_t line_number,
                                           char delimiter);

    /**
     * @brief Parses the type field and converts it to an enum value.
     * @param ss Input string stream for one record.
     * @param line_number Line number of the processed record.
     * @param delimiter Delimiter marking the end of the field.
     * @return Parsed title type.
     */
    static Type parseTypeField(std::istringstream& ss,
                               size_t line_number,
                               char delimiter);

    /**
     * @brief Parses the episodes field for a series record.
     * @param ss Input string stream for one record.
     * @param field_name Logical name of the parsed field.
     * @param line_number Line number of the processed record.
     * @param delimiter Delimiter marking the end of the field.
     * @return Parsed vector of episodes.
     */
    static std::vector<Episode> parseEpisodesField(std::istringstream& ss,
                                                   const std::string& field_name,
                                                   size_t line_number,
                                                   char delimiter);

    /**
     * @brief Parses the movie-specific part of a record and stores the movie.
     * @param ss Input string stream for one record.
     * @param id Parsed common identifier.
     * @param name Parsed common name.
     * @param year Parsed common release year.
     * @param genre Parsed common genre.
     * @param rating Parsed common rating.
     * @param watched Parsed common watched flag.
     * @param actors Parsed common actor set.
     * @param line_number Line number of the processed record.
     * @param database Target database container.
     */
    static void handleMovie(std::istringstream& ss,
                            int id,
                            std::string name,
                            int year,
                            std::string genre,
                            int rating,
                            bool watched,
                            std::set<Actor> actors,
                            size_t line_number,
                            database_t& database);

    /**
     * @brief Parses the series-specific part of a record and stores the series.
     * @param ss Input string stream for one record.
     * @param id Parsed common identifier.
     * @param name Parsed common name.
     * @param year Parsed common release year.
     * @param genre Parsed common genre.
     * @param rating Parsed common rating.
     * @param watched Parsed common watched flag.
     * @param actors Parsed common actor set.
     * @param line_number Line number of the processed record.
     * @param database Target database container.
     */
    static void handleSeries(std::istringstream& ss,
                             int id,
                             std::string name,
                             int year,
                             std::string genre,
                             int rating,
                             bool watched,
                             std::set<Actor> actors,
                             size_t line_number,
                             database_t& database);

    /**
     * @brief Writes the actor set into serialized form.
     * @param stream Output stream receiving serialized actor data.
     * @param actors Actor set to serialize.
     */
    static void writeActors(std::ostream& stream, const std::set<Actor>& actors);

    /**
     * @brief Writes the episode list into serialized form.
     * @param stream Output stream receiving serialized episode data.
     * @param episodes Episode list to serialize.
     */
    static void writeEpisodes(std::ostream& stream, const std::vector<Episode>& episodes);
};

#endif