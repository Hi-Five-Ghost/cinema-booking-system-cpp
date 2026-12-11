#include "Movie.h"
#include <iostream>

Movie::Movie(std::string id, std::string title, int durationMins) {
    this->id = id;
    this->title = title;
    this->durationMins = durationMins;
}

std::string Movie::getId() const {
    return id;
}

std::string Movie::getTitle() const {
    return title;
}

int Movie::getDurationMins() const {
    return durationMins;
}

void Movie::display() const {
    std::cout << "[" << id << "] " << title << " (" << durationMins << " mins)\n";
}