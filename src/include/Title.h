#ifndef TITLE_H_
#define TITLE_H_

#include <iostream>
#include <memory>
#include <optional>
#include <set>
#include <string>

#include "Actor.h"

/**
 * @brief JSON field name for the title identifier.
 */
constexpr char FIELD_ID[] = "id";

/**
 * @brief JSON field name for the title type.
 */
constexpr char FIELD_TYPE[] = "type";

/**
 * @brief JSON field name for the title name.
 */
constexpr char FIELD_NAME[] = "name";

/**
 * @brief JSON field name for the release year.
 */
constexpr char FIELD_YEAR[] = "year";

/**
 * @brief JSON field name for the genre.
 */
constexpr char FIELD_GENRE[] = "genre";

/**
 * @brief JSON field name for the rating.
 */
constexpr char FIELD_RATING[]  = "rating";

/**
 * @brief JSON field name for the watched flag.
 */
constexpr char FIELD_WATCHED[] = "watched";

/**
 * @brief JSON field name for the actors collection.
 */
constexpr char FIELD_ACTORS[]  = "actors";

/**
 * @brief String representation of the movie title type.
 */
constexpr char MOVIE_TYPE[]  = "MOVIE";

/**
 * @brief String representation of the series title type.
 */
constexpr char SERIES_TYPE[] = "SERIES";

/**
 * @brief Supported title categories.
 */
enum class Type {
    MOVIE,  /**< Movie title type. */
    SERIES  /**< Series title type. */
};

/**
 * @brief Abstract base class representing a media title.
 *
 * Stores data common to all titles, such as identifier, name, release year,
 * genre, rating, watched status, and participating actors.
 * This class is intended to be inherited by concrete title types such as
 * movies and series.
 */
class Title {
protected:
    /**
     * @brief Prints JSON fields shared by all derived title types.
     *
     * Writes the common title attributes into the given output stream in JSON
     * format. The concrete title type is supplied by the derived class.
     *
     * @param stream Output stream to write to.
     * @param type_str Null-terminated string representing the title type.
     */
    void print_json_common(std::ostream& stream, const char* type_str) const;

private:
    int id_;                    /**< Unique title identifier. */
    std::string name_;             /**< Title name. */
    int year_;                  /**< Release year. */
    std::string genre_;            /**< Title genre. */
    int rating_;                /**< User-defined rating value. */
    bool watched_{false};          /**< Watched status flag. */
    std::set<Actor> actors_;       /**< Set of actors associated with the title. */

public:
    /**
     * @brief Constructs a title by copying all provided attributes.
     *
     * @param id Unique title identifier.
     * @param name Title name.
     * @param year Release year.
     * @param genre Title genre.
     * @param rating User-defined rating.
     * @param watched Watched status.
     * @param actors Set of actors associated with the title.
     */
    Title(int id,
          const std::string& name,
          int year,
          const std::string& genre,
          int rating,
          bool watched,
          const std::set<Actor>& actors);

    /**
     * @brief Constructs a title by moving movable attributes.
     *
     * @param id Unique title identifier.
     * @param name Title name.
     * @param year Release year.
     * @param genre Title genre.
     * @param rating User-defined rating.
     * @param watched Watched status.
     * @param actors Set of actors associated with the title.
     */
    Title(int id,
          std::string&& name,
          int year,
          std::string&& genre,
          int rating,
          bool watched,
          std::set<Actor>&& actors);

    /**
     * @brief Virtual default destructor.
     */
    virtual ~Title() = default;

    /**
     * @brief Returns the concrete title type.
     *
     * @return Type Enumeration value identifying the derived title kind.
     */
    virtual Type type() const = 0;

    /**
     * @brief Prints the title in JSON format.
     *
     * Implemented by derived classes to output complete JSON representation.
     *
     * @param stream Output stream to write to.
     */
    virtual void print_json(std::ostream& stream = std::cout) const = 0;

    /**
     * @brief Returns the unique identifier.
     *
     * @return Title identifier.
     */
    int id() const;

    /**
     * @brief Returns the title name.
     *
     * @return Constant reference to the title name.
     */
    const std::string& name() const;

    /**
     * @brief Returns the release year.
     *
     * @return Release year.
     */
    int year() const;

    /**
     * @brief Returns the genre.
     *
     * @return Constant reference to the genre string.
     */
    const std::string& genre() const;

    /**
     * @brief Returns the rating.
     *
     * @return Rating value.
     */
    int rating() const;

    /**
     * @brief Returns whether the title was watched.
     *
     * @return True if watched, false otherwise.
     */
    bool watched() const;

    /**
     * @brief Returns the associated actors.
     *
     * @return Constant reference to the set of actors.
     */
    const std::set<Actor>& actors() const;

    /**
     * @brief Sets the title name.
     *
     * @param name New title name.
     */
    void set_name(std::string name);

    /**
     * @brief Sets the release year.
     *
     * @param year New release year.
     */
    void set_year(int year);

    /**
     * @brief Sets the genre.
     *
     * @param genre New genre string.
     */
    void set_genre(std::string genre);

    /**
     * @brief Sets the rating.
     *
     * @param rating New rating value.
     */
    void set_rating(int rating);

    /**
     * @brief Sets the watched flag.
     *
     * @param watched New watched status.
     */
    void set_watched(bool watched);

    /**
     * @brief Sets the actors collection.
     *
     * @param actors New set of actors.
     */
    void set_actors(std::set<Actor> actors);
};

/**
 * @brief Returns the unique identifier.
 *
 * @return Title identifier.
 */
inline int Title::id() const {
    return id_;
}

/**
 * @brief Returns the title name.
 *
 * @return Constant reference to the title name.
 */
inline const std::string& Title::name() const {
    return name_;
}

/**
 * @brief Returns the release year.
 *
 * @return Release year.
 */
inline int Title::year() const {
    return year_;
}

/**
 * @brief Returns the genre.
 *
 * @return Constant reference to the genre string.
 */
inline const std::string& Title::genre() const {
    return genre_;
}

/**
 * @brief Returns the rating.
 *
 * @return Rating value.
 */
inline int Title::rating() const {
    return rating_;
}

/**
 * @brief Returns whether the title was watched.
 *
 * @return True if watched, false otherwise.
 */
inline bool Title::watched() const {
    return watched_;
}

/**
 * @brief Returns the associated actors.
 *
 * @return Constant reference to the set of actors.
 */
inline const std::set<Actor>& Title::actors() const {
    return actors_;
}

/**
 * @brief Writes a title to an output stream.
 *
 * The exact output format depends on the implementation in the corresponding
 * source file, typically delegating to JSON printing logic.
 *
 * @param stream Output stream to write to.
 * @param title Title object to print.
 * @return Reference to the output stream.
 */
std::ostream& operator<<(std::ostream& stream, const Title& title);

#endif