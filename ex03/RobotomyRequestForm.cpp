#include "RobotomyRequestForm.hpp"
#include "Colors.hpp"

RobotomyRequestForm::RobotomyRequestForm()
: AForm("RobotomyRequestForm", 72, 45), _target("default_target") {}

RobotomyRequestForm::RobotomyRequestForm(const std::string& target)
: AForm("RobotomyRequestForm", 72, 45), _target(target) {}

RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm& other)
: AForm(other), _target(other._target) {}

RobotomyRequestForm& RobotomyRequestForm::operator=(const RobotomyRequestForm& other) {
	if (this != &other) {
		AForm::operator=(other);
		this->_target = other._target;
	}
	return *this;
}

RobotomyRequestForm::~RobotomyRequestForm() {}

std::string RobotomyRequestForm::getTarget() const {
	return _target;
}

void RobotomyRequestForm::executeAction() const {
	static bool seeded = false;
	if (!seeded) {
		std::srand(std::time(NULL));
		seeded = true;
	}
	std::cout << "* BZZZZZZZZ... DRRRRRRRRRR... DRILLING NOISES *" << std::endl;

	if (std::rand() % 2 == 0)
		std::cout << YELLOW << _target << " has been robotomized successfully!" << RESET << std::endl;
	else
		std::cout << MAGENTA << "Robotomy of " << _target << " failed." << RESET << std::endl;
}