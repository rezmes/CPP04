#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

int main()
{
	std::cout << "===== 1. Subject test =====" << std::endl;
	{
		const Animal* meta = new Animal();
		const Animal* j = new Dog();
		const Animal* i = new Cat();

		std::cout << j->getType() << " " << std::endl;
		std::cout << i->getType() << " " << std::endl;
		i->makeSound(); //will output the cat sound!
		j->makeSound();
		meta->makeSound();

		delete meta;
		delete j;
		delete i;
	}
	std::cout << std::endl << "===== 2. Wrong family (no virtual) =====" << std::endl;
	{
		const WrongAnimal* meta = new WrongAnimal();
		const WrongCat* wc = new WrongCat();
		const WrongAnimal* i = wc;

		std::cout << i->getType() << " " << std::endl;
		i->makeSound(); // WrongAnimal sound!
		meta->makeSound();

		delete meta;
		delete wc; // deleted through its real type: no virtual destructor needed
	}
	std::cout << std::endl << "===== 3. WrongCat used directly =====" << std::endl;
	{
		WrongCat wc;
		wc.makeSound(); // here WrongCat's own sound
	}
	std::cout << std::endl << "===== 4. Objects on the stack =====" << std::endl;
	{
		Dog d;
		Cat c;
		d.makeSound();
		c.makeSound();
	}
	std::cout << std::endl << "===== 5. Copy constructor and operator= =====" << std::endl;
	{
		Dog original;
		Dog copy(original);
		Dog assigned;
		assigned = original;
		std::cout << copy.getType() << " / " << assigned.getType() << std::endl;
	}
	return 0;
}