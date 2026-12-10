#include "Intern.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

Intern::Intern() {}

Intern::Intern(const Intern&) {}

Intern& Intern::operator=(const Intern&) {
	return *this;
}

Intern::~Intern() {}

static void printMessage(const std::string& formName) {
	std::cout << "Intern creates " << formName << std::endl;
}

AForm* Intern::makeForm(const std::string& formName, const std::string& target) {
	const std::string names[3] = {
		"shrubbery creation",
		"robotomy request",
		"presidential pardon"
	};

	int i = 0;
	while (i < 3 && formName != names[i])
		i++;
	
	switch (i) {
		case 0:
			printMessage(formName);
			return new ShrubberyCreationForm(target);
		case 1:
			printMessage(formName);
			return new RobotomyRequestForm(target);
		case 2:
			printMessage(formName);
			return new PresidentialPardonForm(target);
		default:
			std::cout << "Error: Intern cannot create unknown form \"" << formName << "\"" << std::endl;
			return NULL;
	}
}