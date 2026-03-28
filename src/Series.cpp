#include "Series.h"

#include <utility> 

Series::Series(int id,
               const std::string& name,
               int year,
               const std::string& genre,
               int rating,
               bool watched,
               const std::set<Actor>& actors,
               const std::vector<Episode>& episodes)
    : Title(id, name, year, genre, rating, watched, actors),
      episodes_(episodes) {}

Series::Series(int id,
               std::string&& name,
               int year,
               std::string&& genre,
               int rating,
               bool watched,
               std::set<Actor>&& actors,
               std::vector<Episode>&& episodes)
    : Title(id, std::move(name), year, std::move(genre), rating, watched, std::move(actors)),
      episodes_(std::move(episodes)) {}

Type Series::type() const {
    return Type::SERIES;
}

void Series::print_json(std::ostream& stream) const {
    print_json_common(stream, SERIES_TYPE);

    if (!episodes_.empty()) {
        stream << ", " << FIELD_EPISODES << ": [ ";
        bool first = true;
        for (const Episode& ep : episodes_) {
            if (!first) {
                stream << ", ";
            }
            ep.print_json(stream);
            first = false;
        }
        stream << " ]";
    }

    stream << " }";
}
