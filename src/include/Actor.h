#ifndef ACTOR_H_
#define ACTOR_H_

#include <iostream>
#include <string>

/**
 * @brief Minimum allowed year of birth for an actor.
 */
constexpr int ACTOR_MIN_YEAR = 1900;

/**
 * @brief Maximum allowed year of birth for an actor.
 */
constexpr int ACTOR_MAX_YEAR = 2026;

/**
 * @brief JSON key for actor name.
 */
constexpr char ACTOR_NAME[] = "name";

/**
 * @brief JSON key for actor surname.
 */
constexpr char ACTOR_SURNAME[] = "surname";

/**
 * @brief JSON key for actor year.
 */
constexpr char ACTOR_YEAR[] = "year";

/**
 * @class Actor
 * @brief Represents an actor with name, surname, and year of birth.
 */
class Actor {
private:
    std::string name_;
    std::string surname_;
    int year_;

public:
    /**
     * @brief Constructs an empty actor.
     */
    Actor() = default;

    /**
     * @brief Constructs an actor from constant string references.
     * @param name Actor's first name.
     * @param surname Actor's surname.
     * @param year Actor's year of birth.
     */
    Actor(const std::string& name, const std::string& surname, int year);

    /**
     * @brief Constructs an actor from rvalue strings.
     * @param name Actor's first name.
     * @param surname Actor's surname.
     * @param year Actor's year of birth.
     */
    Actor(std::string&& name, std::string&& surname, int year);

    /**
     * @brief Returns the actor's first name.
     * @return Constant reference to the first name.
     */
    const std::string& name() const;

    /**
     * @brief Returns the actor's surname.
     * @return Constant reference to the surname.
     */
    const std::string& surname() const;

    /**
     * @brief Returns the actor's year of birth.
     * @return Year of birth.
     */
    int year() const;

    /**
     * @brief Prints actor data in JSON-like format.
     * @param stream Output stream.
     */
    void print_json(std::ostream& stream = std::cout) const;

    /**
     * @brief Reads actor data from an input stream.
     * @param stream Input stream.
     * @param actor Actor object to fill.
     * @return Reference to the input stream.
     */
    friend std::istream& operator>>(std::istream& stream, Actor& actor);
};

/**
 * @brief Returns the actor's first name.
 * @return Constant reference to the first name.
 */
inline const std::string& Actor::name() const {
    return name_;
}

/**
 * @brief Returns the actor's surname.
 * @return Constant reference to the surname.
 */
inline const std::string& Actor::surname() const {
    return surname_;
}

/**
 * @brief Returns the actor's year of birth.
 * @return Year of birth.
 */
inline int Actor::year() const {
    return year_;
}

/**
 * @brief Compares two actors.
 * @param actor1 First actor.
 * @param actor2 Second actor.
 * @return True if actor1 is less than actor2.
 */
bool operator<(const Actor& actor1, const Actor& actor2);

/**
 * @brief Writes actor data to an output stream.
 * @param stream Output stream.
 * @param actor Actor to write.
 * @return Reference to the output stream.
 */
std::ostream& operator<<(std::ostream& stream, const Actor& actor);

#endif // ACTOR_H_