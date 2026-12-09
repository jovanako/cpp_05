#include "ShrubberyCreationForm.hpp"
#include <fstream>

ShrubberyCreationForm::ShrubberyCreationForm()
	: AForm("ShrubberyCreationForm", 145, 137) , _target("default_target") {}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string& target)
	: AForm("ShrubberyCreationForm", 145, 137), _target(target) {}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm& other)
	: AForm(other), _target(other._target) {}

ShrubberyCreationForm& ShrubberyCreationForm::operator=(const ShrubberyCreationForm& other) {
	if (this != &other) {
		AForm::operator=(other);
		this->_target = other._target;
	}
	return *this;
}

ShrubberyCreationForm::~ShrubberyCreationForm() {}

std::string ShrubberyCreationForm::getTarget() const {
	return _target;
}

void ShrubberyCreationForm::executeAction() const {
	std::string filename = this->_target + "_shrubbery";
	std::ofstream outfile (filename.c_str());
	if (!outfile.is_open()) {
		std::cerr << "Error: Could not open file " << filename << std::endl;
		return;
	}

	outfile << "       _-_\n"
			<< "    /~~   ~~\\\n"
			<< " /~~          ~~\\\n"
			<< "{                }\n"
			<< " \\  _-     -_  /\n"
			<< "   ~  \\\\ //  ~\n"
			<< "       |  |\n"
			<< "       |  |\n"
			<< "      //  \\\\\n";
	
	outfile.close();
}