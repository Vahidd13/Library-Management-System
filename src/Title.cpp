#include "Title.h"

#include <utility>

Title::Title(int id,
             const std::string& name,
             int year,
             const std::string& genre,
             int rating,
             bool watched,
             const std::set<Actor>& actors)
    : id_(id),
      name_(name),
      year_(year),
      genre_(genre),
      rating_(rating),
      watched_(watched),
      actors_(actors) {}

Title::Title(int id,
             std::string&& name,
             int year,
             std::string&& genre,
             int rating,
             bool watched,
             std::set<Actor>&& actors)
    : id_(id),
      name_(std::move(name)),
      year_(year),
      genre_(std::move(genre)),
      rating_(rating),
      watched_(watched),
      actors_(std::move(actors)) {}

void Title::set_name(std::string name) {
    name_ = std::move(name);
}

void Title::set_year(int year) {
    year_ = year;
}

void Title::set_genre(std::string genre) {
    genre_ = std::move(genre);
}

void Title::set_rating(int rating) {
    rating_ = rating;
}

void Title::set_watched(bool watched) {
    watched_ = watched;
}

void Title::set_actors(std::set<Actor> actors) {
    actors_ = std::move(actors);
}

void Title::print_json_common(std::ostream& stream, const char* type_str) const {
    stream << "{ "
           << FIELD_TYPE << ": \"" << type_str << "\", "
           << FIELD_ID << ": " << id_ << ", "
           << FIELD_NAME << ": \"" << name_ << "\", "
           << FIELD_YEAR << ": " << year_ << ", "
           << FIELD_GENRE << ": \"" << genre_ << "\", "
           << FIELD_RATING << ": " << rating_ << ", "
           << FIELD_WATCHED << ": " << (watched_ ? 1 : 0);

    if (!actors_.empty()) {
        stream << ", " << FIELD_ACTORS << ": [ ";
        bool first = true;
        for (const Actor& actor : actors_) {
            if (!first) {
                stream << ", ";
            }
            stream << actor;
            first = false;
        }
        stream << " ]";
    }  // not closing braces, I'll add more params after creating movie and series subclasses.
}

std::ostream& operator<<(std::ostream& stream, const Title& title) {
    title.print_json(stream);
    return stream;
}
