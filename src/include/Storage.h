#ifndef STORAGE_H_
#define STORAGE_H_

#include <memory>
#include <vector>

#include "Title.h"

/**
 * @brief Container type used to store all titles in the database.
 *
 * This alias defines the main storage structure of the project.
 * Each element is a shared pointer to a @c Title object, which allows
 * polymorphic storage of derived classes such as Movie and Series.
 */
using database_t = std::vector<std::shared_ptr<Title>>; 

#endif