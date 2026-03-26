#include "Actor.h"

#include "Exception.h"
#include <format>
#include <utility>

Actor::Actor(const std::string& name, const std::string& surname, int year)
    : name_(name), surname_(surname), year_(year) {}

Actor::Actor(std::string&& name, std::string&& surname, int year)
    : name_(std::move(name)), surname_(std::move(surname)), year_(year) {
    if (name_.empty()) {
        throw Exception{INPUT_ERR_CODE, "Actor name cannot be empty"};
    }
    if (surname_.empty()) {
        throw Exception{INPUT_ERR_CODE, "Actor surname cannot be empty"};
    }
    if (year_ < ACTOR_MIN_YEAR || year_ > ACTOR_MAX_YEAR) {
        throw Exception{INPUT_ERR_CODE, "Actor year out of range"};
    }
}

bool operator<(const Actor& actor1, const Actor& actor2) {
    if (actor1.surname() < actor2.surname()) {
        return true;
    } else if (actor2.surname() < actor1.surname()) {
        return false;
    } else if (actor1.name() < actor2.name()) {
        return true;
    } else if (actor2.name() < actor1.name()) {
        return false;
    }
    return actor1.year() < actor2.year();
}

void Actor::print_json(std::ostream& stream) const {
    stream << "{ "
           << ACTOR_NAME << ": \"" << name_ << "\", "
           << ACTOR_SURNAME << ": \"" << surname_ << "\", "
           << ACTOR_YEAR << ": " << year_
           << " }";
}

std::ostream& operator<<(std::ostream& stream, const Actor& actor) {
    actor.print_json(stream);
    return stream;
}

std::istream& operator>>(std::istream& stream, Actor& actor) {
    if (!(stream >> actor.name_)) {
        throw Exception{
            PARSE_ERR_CODE,
            std::format("Missing attribute <{}>", ACTOR_NAME)
        };
    }

    if (!(stream >> actor.surname_)) {
        throw Exception{
            PARSE_ERR_CODE,
            std::format("Missing attribute <{}>", ACTOR_SURNAME)
        };
    }

    if (!(stream >> actor.year_)) {
        throw Exception{
            PARSE_ERR_CODE,
            std::format("Missing, invalid, or overflow value in attribute <{}>", ACTOR_YEAR)
        };
    }

    if (actor.year_ < ACTOR_MIN_YEAR || actor.year_ > ACTOR_MAX_YEAR) {
        throw Exception{
            PARSE_ERR_CODE,
            std::format("Integer <{}> out of range <{}, {}> in attribute <{}>",
                        actor.year_, ACTOR_MIN_YEAR, ACTOR_MAX_YEAR, ACTOR_YEAR)
        };
    }

    return stream;
}
