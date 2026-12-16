#include "Cat.hpp"

Cat::Cat() : Animal(), _brain(new Brain())
{
	type = "Cat";
	std::cout << "Cat default constructor called" << std::endl;
}

Cat::Cat(const Cat& other) : Animal(other), _brain(new Brain(*other._brain))
{
	std::cout << "Cat copy constructor called" << std::endl;
}

Cat& Cat::operator=(const Cat& other)
{
	std::cout << "Cat copy assignment operator called" << std::endl;
	if (this != &other)
	{
		Animal::operator=(other);
		*_brain = *other._brain;
	}
	return *this;
}

Cat::~Cat()
{
	delete _brain;
	std::cout << "Cat destructor called" << std::endl;
}

void Cat::makeSound() const
{
	std::cout << "Meow" << std::endl;
}

void Cat::setIdea(int index, const std::string& idea)
{
	if (index >= 0 && index < 100)
		_brain->ideas[index] = idea;
}

const std::string& Cat::getIdea(int index) const
{
	static const std::string empty = "";

	if (index < 0 || index >= 100)
		return empty;
	return _brain->ideas[index];
}