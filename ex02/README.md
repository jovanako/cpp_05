```
ShrubberyCreationForm & ShrubberyCreationForm::operator=(const ShrubberyCreationForm& other) {
	if (this != &other) {
		AForm::operator=(other);
		this->_target = other._target;
	}
	return *this;
}
```
In the code above (line 3), `this` is a **pointer** holding the memory address of the current  object (type `ShrubberyCreationForm*`), while `other` is a reference to the right-hand object (type `const ShrubberyCreationForm&`).

- `this`: The memory address where the current instance lives.
- `other`: An alias for the instance passed as an argument.
- `&other`: The address-of operator applied to `other`, giving its memory address.

Comparing `this != &other` compares two **memory addresses (pointers)** to verify if both objects are located at the exact same place in memory (self-assignment check).

If you wrote `this != other`, the compiler would attempt to compare a pointer (`ShrubberyCreationForm*`) directly with an object reference (`const ShrubberyCreationForm&`), which causes a compilation type mismatch error unless an `operator!=` is explicitly defined.