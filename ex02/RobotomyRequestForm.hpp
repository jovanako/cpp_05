#ifndef RRFORM_HPP
#define RRFORM_HPP

#include "AForm.hpp"
#include <string>

class RobotomyRequestForm : public AForm {
	private:
		std::string _target;
	public:
		RobotomyRequestForm();
		RobotomyRequestForm(std::string const & target);
		RobotomyRequestForm(const RobotomyRequestForm& other);
		RobotomyRequestForm & operator=(const RobotomyRequestForm& other);
		virtual ~RobotomyRequestForm();

		std::string getTarget() const;

		virtual void execute(Bureaucrat const & executor) const;
};

#endif