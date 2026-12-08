#include "Bureaucrat.hpp"
#include "Form.hpp"
#include "Colors.hpp"
#include <iostream>

void testFormCreation(const std::string& name, int gradeToSign, int gradeToExec) {
	std::cout <<  CYAN << "\n--- Testing creation of Form: " << name
			  << " (Sign: " << gradeToSign << " Exec: " << gradeToExec << ") ---"
			  << RESET << std::endl;
	try {
		Form f(name, gradeToSign, gradeToExec);
		std::cout << GREEN << "Successfully created: " << f << RESET << std::endl;
	}
	catch (std::exception& e) {
		std::cout << RED << "Exception caught during Form construction: " << e.what() << RESET << std::endl;
	}
}

int main() {
	// 1. Valid and Invalid Form Instantiations
	std::cout << BOLD_WHITE << "========== 1. FORM CREATION TESTS ==========" << RESET << std::endl;
	testFormCreation("TaxForm", 50, 25);
	testFormCreation("TopBoundary", 1, 1);
	testFormCreation("BottomBoundary", 150, 150);
	testFormCreation("NegativeGrade", -1, 50);
	testFormCreation("InvalidSignHigh", 0, 50);
	testFormCreation("InvalidSignLow", 151, 50);
	testFormCreation("InvalidExecHigh", 50, 0);
	testFormCreation("InvalidExecLow", 50, 151);

	// 2. Successful Signing Test
	std::cout << BOLD_WHITE << "\n========== 2. SUCCESSFUL SIGNING ==========" << RESET << std::endl;
	try {
		Bureaucrat boss("Alice", 10);
		Form easyForm("Vacation Request", 50, 20);

		std::cout << boss << std::endl;
		std::cout << YELLOW << "Before attempt: " << easyForm << RESET << std::endl;

		boss.signForm(easyForm);

		std::cout << YELLOW << "After attempt: " << easyForm << RESET << std::endl;
	}
	catch (const std::exception& e) {
		std::cout << RED << "Unexpected error: " << e.what() << RESET << std::endl;
	}

	// 3. Failed Signing Test (Grade too low)
	std::cout << BOLD_WHITE << "\n========== 3. FAILED SIGNING (GRADE TOO LOW) ==========" << RESET << std::endl;
	try {
		Bureaucrat intern("Bob", 120);
		Form strictForm("Top Secret Budget", 50, 20);

		std::cout << intern << std::endl;
		std::cout << YELLOW << "Before attempt: " << strictForm << RESET << std::endl;

		intern.signForm(strictForm);

		std::cout << YELLOW << "After attempt: " << strictForm << RESET << std::endl;
	}
	catch (std::exception& e) {
		std::cout << RED << "Unexpected error: " << e.what() << RESET << std::endl;
	}

	// 4. Direct beSigned() Exception Test
	std::cout << BOLD_WHITE << "\n========== 4. DIRECT beSigned() EXCEPTION TEST ==========" << RESET << std::endl;
	try {
		Bureaucrat charlie("Charlie", 100);
		Form secretDoc("Confidential", 50, 10);

		std::cout << YELLOW << "Directly invoking beSigned() on " << secretDoc.getName() << "..." << RESET << std::endl;
		secretDoc.beSigned(charlie);
	}
	catch (std::exception& e) {
		std::cout << RED << "Direct call caught expected exception: " << e.what() << RESET << std::endl;
	}

	// 5. Orthodox Canonical Form Copy and Assignment Test
	std::cout << BOLD_WHITE << "\n========== 5. FORM CANONICAL FORM TESTS ==========" << RESET << std::endl;
	Form original("Contract", 40, 20);
	Bureaucrat highGrade("Diana", 1);
	highGrade.signForm(original);

	Form copy(original);
	std::cout << "<Original> " << original << std::endl;
	std::cout << "<Copy> " << copy << std::endl;

	Form assigned("Draft", 100, 100);
	std::cout << YELLOW << "<Assigned (before)> " << assigned << RESET << std::endl;
	assigned = original;
	std::cout << YELLOW << "<Assigned (after)> " << assigned << RESET << std::endl;

	// 6. Boundary Signing Test
	std::cout << BOLD_WHITE << "\n========== 6. BOUNDARY SIGNING TEST ==========" << RESET << std::endl;
	try {
		Bureaucrat edge("Eve", 51);
		Form boundaryForm("Boundary Form", 50, 20);

		std::cout << edge << std::endl;
		edge.signForm(boundaryForm); // should fail (51 > 50)

		edge.incrementGrade(); //now grade 50
		std::cout << edge << std::endl;
		edge.signForm(boundaryForm); // should succeed (50 <= 50)
		std::cout << YELLOW << "After increment: " << boundaryForm << RESET << std::endl;
	}
	catch (const std::exception& e) {
		std::cout << RED << "Unexpected error: " << e.what() << RESET << std::endl;
	}

	return 0;
}