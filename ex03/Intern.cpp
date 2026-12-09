#include "Intern.hpp"

Intern::Intern() {}

Intern::Intern(const Intern&) {}

Intern& Intern::operator=(const Intern&) {
	return *this;
}

Intern::~Intern() {}

AForm* Intern::makeForm(std::string formName, std::string formTarget) {
}