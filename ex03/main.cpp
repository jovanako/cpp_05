#include <iostream>
#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "Intern.hpp"
#include "Colors.hpp"

static void printHeader(const std::string& title) {
	std::cout << "\n" << CYAN << "========== " << title << " ==========" << RESET << std::endl;
}

int main() {
	Bureaucrat boss("Boss", 1);
	Bureaucrat low("Low", 150);
	Intern someRandomIntern;

	printHeader("1. Subject example (robotomy request)");
	{
		AForm* rrf;
		rrf = someRandomIntern.makeForm("robotomy request", "Bender");
		if (rrf) {
			std::cout << *rrf << std::endl;
			boss.signForm(*rrf);
			boss.executeForm(*rrf);
			delete rrf;
		}
	}

	printHeader("2. All valid forms");
	{
		const std::string formNames[3] = {
			"shrubbery creation",
			"robotomy request",
			"presidential pardon"
		};
		const std::string targets[3] = {
			"office",
			"Marvin",
			"Arthur Dent"
		};

		for (int i = 0; i < 3; i++) {
			AForm* form = someRandomIntern.makeForm(formNames[i], targets[i]);
			if (form) {
				std::cout << *form << std::endl;
				boss.signForm(*form);
				boss.executeForm(*form);
				delete form;
			}
		}
	}

	printHeader("3. Unknown / Invalid form names");
	{
		const std::string badNames[3] = {
			"coffee making",
			"",
			"Robotomy Request"
		};

		for (int i = 0; i < 3; i++) {
			AForm* form = someRandomIntern.makeForm(badNames[i], "Nobody");
			if (form == NULL)
				std::cout << "Returned NULL as expected." << std::endl;
			else
				delete form;
		}
	}

	printHeader("4. Execution & signing failures on intern-created form");
	{
		AForm* form = someRandomIntern.makeForm("presidential pardon", "Ford Prefect");
		if (form) {
			boss.executeForm(*form); // fail: unsigned
			low.signForm(*form);     // fail: grade too low
			boss.signForm(*form);    // ok
			low.executeForm(*form);  // fail: grade too low
			boss.executeForm(*form); // ok
			delete form;
		}
	}

	printHeader("5. Intern copy constructor & copy assignment");
	{
		Intern copy(someRandomIntern);
		Intern assigned;
		assigned = someRandomIntern;

		AForm* f1 = copy.makeForm("shrubbery creation", "copy_garden");
		AForm* f2 = assigned.makeForm("presidential pardon", "Trillian");

		if (f1) {
			boss.signForm(*f1);
			boss.executeForm(*f1);
			delete f1;
		}
		if (f2) {
			boss.signForm(*f2);
			boss.executeForm(*f2);
			delete f2;
		}
	}

	return 0;
}