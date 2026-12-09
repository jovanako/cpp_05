#include <iostream>
#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "Colors.hpp"

static void printHeader(const std::string& title) {
	std::cout << "\n" << CYAN << "========== " << title << " ==========" << RESET << std::endl;
}

int main() {
	// Uncommenting the line below should fail to compile because AForm is abstract:
	// AForm abstractTest("Invalid", 10, 10);

	printHeader("1. ShrubberyCreationForm (sign: 145, exec: 137)");
	{
		Bureaucrat intern("Intern", 145);
		Bureaucrat gardener("Gardener", 137);
		ShrubberyCreationForm shrub("garden");

		std::cout << shrub << std::endl;

		// Fail: form is not signed yet
		gardener.executeForm(shrub);

		// Sign at exact required grade (145)
		intern.signForm(shrub);

		// Fail: grade 145 is too low to execute (needs 137)
		intern.executeForm(shrub);

		// Success: exact required exec grade (137) -> creates garden_shrubbery
		gardener.executeForm(shrub);
	}

	printHeader("2. RobotomyRequestForm (sign: 72, exec: 45)");
	{
		Bureaucrat clerk("Clerk", 72);
		Bureaucrat mid("Mid", 50);
		Bureaucrat surgeon("Surgeon", 45);
		RobotomyRequestForm robo("Bender");

		std::cout << robo << std::endl;

		// Fail: unsigned
		surgeon.executeForm(robo);

		// Sign at exact required grade (72)
		clerk.signForm(robo);

		// Fail: grade 50 is too low to execute (needs 45)
		mid.executeForm(robo);

		// Success: run several times to verify ~50% success / 50% failure
		for (int i = 0; i < 6; i++) {
			surgeon.executeForm(robo);
		}
	}

	printHeader("3. PresidentialPardonForm (sign: 25, exec: 5)");
	{
		Bureaucrat low("Low", 30);
		Bureaucrat manager("Manager", 25);
		Bureaucrat vp("VP", 10);
		Bureaucrat president("President", 5);
		PresidentialPardonForm pardon("Arthur Dent");

		std::cout << pardon << std::endl;

		// Fail: grade too low to sign
		low.signForm(pardon);

		// Fail: unsigned
		president.executeForm(pardon);

		// Sign at exact required grade (25)
		manager.signForm(pardon);

		// Success: exact required exec grade (5)
		president.executeForm(pardon);

		// Fail: grade too low to execute
		vp.executeForm(pardon);
	}

	printHeader("4. Polymorphism (AForm*) & Direct execute()");
	{
		Bureaucrat boss("Boss", 1);
		AForm* forms[3];
		forms[0] = new ShrubberyCreationForm("park");
		forms[1] = new RobotomyRequestForm("Marvin");
		forms[2] = new PresidentialPardonForm("Ford Prefect");

		for (int i = 0; i < 3; i++) {
			boss.signForm(*forms[i]);
			boss.executeForm(*forms[i]);
			delete forms[i]; // tests virtual destructor
		}
	}

	printHeader("5. Copy Constructor & Copy Assignment");
	{
		Bureaucrat boss("Boss", 1);
		PresidentialPardonForm original("Trillian");
		boss.signForm(original);

		PresidentialPardonForm copy(original);
		PresidentialPardonForm assigned;
		assigned = original;

		std::cout << "Copy:		" << copy << " (target: " << copy.getTarget() << ")" << std::endl;
		std::cout << "Assigned:	" << assigned << " (target: " << assigned.getTarget() << ")" << std::endl;

		boss.executeForm(copy);
		boss.executeForm(assigned);
	}

	return 0;
}