#ifndef SCFORM_HPP
#define SCFORM_HPP

#include "AForm.hpp"
#include <string>

class ShrubberyCreationForm : public AForm {
	private:
		std::string _target;
	public:
		ShrubberyCreationForm();
		ShrubberyCreationForm(const std::string & target);
		ShrubberyCreationForm(const ShrubberyCreationForm& other);
		ShrubberyCreationForm & operator=(const ShrubberyCreationForm& other);
		virtual ~ShrubberyCreationForm();

		std::string getTarget() const;

		virtual void execute(const Bureaucrat & executor) const;
};

#endif