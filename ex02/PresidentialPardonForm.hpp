#ifndef PPFORM_HPP
#define PPFORM_HPP

#include "AForm.hpp"
#include <string>

class PresidentialPardonForm : public AForm {
	private:
		std::string _target;
	public:
		PresidentialPardonForm();
		PresidentialPardonForm(const std::string & target);
		PresidentialPardonForm(const PresidentialPardonForm& other);
		PresidentialPardonForm & operator=(const PresidentialPardonForm& other);
		virtual ~PresidentialPardonForm();

		std::string getTarget() const;

		virtual void execute(const Bureaucrat & executor) const;
};

#endif