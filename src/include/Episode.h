#ifndef EPISODE_H_
#define EPISODE_H_

#include <iostream>
#include <string>

/**
 * @brief Minimum allowed season number.
 */
constexpr int MIN_SEASON = 1;

/**
 * @brief Maximum allowed season number.
 */
constexpr int MAX_SEASON = 1000;

/**
 * @brief Minimum allowed episode number.
 */
constexpr int MIN_EPISODE_NO = 1;

/**
 * @brief Maximum allowed episode number.
 */
constexpr int MAX_EPISODE_NO = 100000;

/**
 * @brief JSON key for episode season.
 */
constexpr char EPISODE_SEASON[] = "season";

/**
 * @brief JSON key for episode number.
 */
constexpr char EPISODE_NUMBER[] = "episode";

/**
 * @brief JSON key for episode name.
 */
constexpr char EPISODE_NAME[] = "name";

/**
 * @brief JSON key for watched state.
 */
constexpr char EPISODE_WATCHED[] = "watched";

/**
 * @class Episode
 * @brief Represents one episode of a series.
 */
class Episode {
private:
    int season_;
    int number_;
    std::string name_;
    bool watched_{false};

public:
    /**
     * @brief Constructs an empty episode.
     */
    Episode() = default;

    /**
     * @brief Constructs an episode from constant string reference.
     * @param season Season number.
     * @param number Episode number.
     * @param name Episode title.
     * @param watched Watched flag.
     */
    Episode(int season, int number, const std::string& name, bool watched);

    /**
     * @brief Constructs an episode from rvalue string.
     * @param season Season number.
     * @param number Episode number.
     * @param name Episode title.
     * @param watched Watched flag.
     */
    Episode(int season, int number, std::string&& name, bool watched);

    /**
     * @brief Returns the season number.
     * @return Season number.
     */
    int season() const;

    /**
     * @brief Returns the episode number.
     * @return Episode number.
     */
    int number() const;

    /**
     * @brief Returns the episode title.
     * @return Constant reference to the title.
     */
    const std::string& name() const;

    /**
     * @brief Returns whether the episode was watched.
     * @return True if watched, otherwise false.
     */
    bool watched() const;

    /**
     * @brief Sets the watched state.
     * @param watched New watched state.
     */
    void set_watched(bool watched);

    /**
     * @brief Prints episode data in JSON-like format.
     * @param stream Output stream.
     */
    void print_json(std::ostream& stream = std::cout) const;
};

/**
 * @brief Returns the season number.
 * @return Season number.
 */
inline int Episode::season() const {
    return season_;
}

/**
 * @brief Returns the episode number.
 * @return Episode number.
 */
inline int Episode::number() const {
    return number_;
}

/**
 * @brief Returns the episode title.
 * @return Constant reference to the title.
 */
inline const std::string& Episode::name() const {
    return name_;
}

/**
 * @brief Returns whether the episode was watched.
 * @return True if watched, otherwise false.
 */
inline bool Episode::watched() const {
    return watched_;
}

#endif // EPISODE_H_