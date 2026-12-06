#ifndef SCFORM_HPP
#define SCFORM_HPP

#include "AForm.hpp"
#include <string>

class ShrubberyCreationForm : public AForm {
	private:
		std::string _target;
	public:
		ShrubberyCreationForm();
		ShrubberyCreationForm(std::string const & target);
		ShrubberyCreationForm(const ShrubberyCreationForm& other);
		ShrubberyCreationForm & operator=(const ShrubberyCreationForm& other);
		virtual ~ShrubberyCreationForm();

		std::string getTarget() const;

		virtual void execute(Bureaucrat const & executor) const;
};

#endif