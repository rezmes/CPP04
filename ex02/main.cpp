#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

int main()
{
	// const Animal* meta = new Animal(); // does not compile: Animal is abstract
	// Animal a;                          // does not compile either
	
	std::cout << "===== 1. Subject test =====" << std::endl;
	{
		const Animal* j = new Dog();
		const Animal* i = new Cat();

		delete j;//should not create a leak
		delete i;
	}
	std::cout << std::endl << "===== 2. Array of Animals (half Dog, half Cat) =====" << std::endl;
	{
		const int	size = 4;
		Animal*		animals[size];

		for (int k = 0; k < size; k++)
		{
			if (k < size / 2)
				animals[k] = new Dog();
			else
				animals[k] = new Cat();
		}
		std::cout << "--- sounds ---" << std::endl;
		for (int k = 0; k < size; k++)
			animals[k]->makeSound();
		std::cout << "--- delete as Animal ---" << std::endl;
		for (int k = 0; k < size; k++)
			delete animals[k];
	}
	std::cout << std::endl << "===== 3. Deep copy: copy constructor =====" << std::endl;
	{
		Dog original;
		original.setIdea(0, "chase the cat");

		Dog copy(original);
		original.setIdea(0, "eat the bone");

		std::cout << "original idea: " << original.getIdea(0) << std::endl;
		std::cout << "copy idea:     " << copy.getIdea(0) << std::endl;
	}
	std::cout << std::endl << "===== 4. Deep copy: operator= =====" << std::endl;
	{
		Cat a;
		Cat b;
		a.setIdea(0, "sleep on the sofa");

		b = a;
		a.setIdea(0, "knock the glass off the table");

		std::cout << "a idea: " << a.getIdea(0) << std::endl;
		std::cout << "b idea: " << b.getIdea(0) << std::endl;
	}
	std::cout << std::endl << "===== 5. Copy goes out of scope first =====" << std::endl;
	{
		Dog basic;
		basic.setIdea(1, "guard the house");
		{
			Dog tmp = basic;
			std::cout << "tmp idea: " << tmp.getIdea(1) << std::endl;
		}
		std::cout << "basic still has: " << basic.getIdea(1) << std::endl;
	}
	return 0;
}