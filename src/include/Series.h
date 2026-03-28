#ifndef SERIES_H_
#define SERIES_H_

#include "Title.h"
#include "Episode.h"

#include <vector>

constexpr char FIELD_EPISODES[] = "episodes";

/**
 * @class Series
 * @brief Represents a series title.
 */
class Series : public Title {
private:
    std::vector<Episode> episodes_; /**< Container of episodes belonging to the series. */

public:
    /**
     * @brief Constructs a Series object using lvalue references.
     * @param id The series identifier.
     * @param name The series name.
     * @param year The release year.
     * @param genre The series genre.
     * @param rating The series rating.
     * @param watched Indicates whether the series has been watched.
     * @param actors The set of actors in the series.
     * @param episodes The list of episodes.
     */
    Series(int id,
           const std::string& name,
           int year,
           const std::string& genre,
           int rating,
           bool watched,
           const std::set<Actor>& actors,
           const std::vector<Episode>& episodes);

    /**
     * @brief Constructs a Series object using rvalue references.
     * @param id The series identifier.
     * @param name The series name.
     * @param year The release year.
     * @param genre The series genre.
     * @param rating The series rating.
     * @param watched Indicates whether the series has been watched.
     * @param actors The set of actors in the series.
     * @param episodes The list of episodes.
     */
    Series(int id,
           std::string&& name,
           int year,
           std::string&& genre,
           int rating,
           bool watched,
           std::set<Actor>&& actors,
           std::vector<Episode>&& episodes);

    /**
     * @brief Returns the list of episodes as a constant reference.
     * @return Constant reference to the episode container.
     */
    const std::vector<Episode>& episodes() const;

    /**
     * @brief Returns the list of episodes.
     * @return Reference to the episode container.
     */
    std::vector<Episode>& episodes();

    /**
     * @brief Returns the type of the title.
     * @return The title type.
     */
    Type type() const override;

    /**
     * @brief Prints the series in JSON format.
     * @param stream The output stream.
     */
    void print_json(std::ostream& stream = std::cout) const override;
};

/**
 * @brief Returns the list of episodes as a constant reference.
 * @return Constant reference to the episode container.
 */
inline const std::vector<Episode>& Series::episodes() const {
    return episodes_;
}

/**
 * @brief Returns the list of episodes.
 * @return Reference to the episode container.
 */
inline std::vector<Episode>& Series::episodes() {
    return episodes_;
}

#endif