#include "Movie.h"

#include <utility>

Movie::Movie(int id,
             const std::string& name,
             int year,
             const std::string& genre,
             int rating,
             bool watched,
             const std::set<Actor>& actors,
             std::optional<int> length)
    : Title(id, name, year, genre, rating, watched, actors),
      length_(length) {}

Movie::Movie(int id,
             std::string&& name,
             int year,
             std::string&& genre,
             int rating,
             bool watched,
             std::set<Actor>&& actors,
             std::optional<int> length)
    : Title(id, std::move(name), year, std::move(genre), rating, watched, std::move(actors)),
      length_(length) {}

Type Movie::type() const {
    return Type::MOVIE;
}

void Movie::print_json(std::ostream& stream) const {
    print_json_common(stream, MOVIE_TYPE);

    if (length_) {
        stream << ", " << FIELD_LENGTH << ": " << *length_;
    }

    stream << " }";
}

