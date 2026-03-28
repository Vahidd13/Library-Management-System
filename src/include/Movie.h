#ifndef MOVIE_H_
#define MOVIE_H_

#include "Title.h"
#include "Episode.h"

#include <optional>
#include <vector>

constexpr char FIELD_LENGTH[]   = "length";

/**
 * @class Movie
 * @brief Represents a movie title.
 */
class Movie : public Title {
private:
    std::optional<int> length_; /**< Optional movie length in minutes. */

public:
    /**
     * @brief Constructs a Movie object using lvalue references.
     * @param id The movie identifier.
     * @param name The movie name.
     * @param year The release year.
     * @param genre The movie genre.
     * @param rating The movie rating.
     * @param watched Indicates whether the movie has been watched.
     * @param actors The set of actors in the movie.
     * @param length The optional movie length in minutes.
     */
    Movie(int id,
          const std::string& name,
          int year,
          const std::string& genre,
          int rating,
          bool watched,
          const std::set<Actor>& actors,
          std::optional<int> length);

    /**
     * @brief Constructs a Movie object using rvalue references.
     * @param id The movie identifier.
     * @param name The movie name.
     * @param year The release year.
     * @param genre The movie genre.
     * @param rating The movie rating.
     * @param watched Indicates whether the movie has been watched.
     * @param actors The set of actors in the movie.
     * @param length The optional movie length in minutes.
     */
    Movie(int id,
          std::string&& name,
          int year,
          std::string&& genre,
          int rating,
          bool watched,
          std::set<Actor>&& actors,
          std::optional<int> length);

    /**
     * @brief Returns the movie length.
     * @return The optional movie length in minutes.
     */
    std::optional<int> length() const;

    /**
     * @brief Returns the type of the title.
     * @return The title type.
     */
    Type type() const override;

    /**
     * @brief Prints the movie in JSON format.
     * @param stream The output stream.
     */
    void print_json(std::ostream& stream = std::cout) const override;
};

/**
 * @brief Returns the movie length.
 * @return The optional movie length in minutes.
 */
inline std::optional<int> Movie::length() const {
    return length_;
}


#endif