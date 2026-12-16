#include <iostream>
#include "AMateria.hpp"
#include "Ice.hpp"
#include "Cure.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include "IMateriaSource.hpp"
#include "MateriaSource.hpp"

static void subjectTest()
{
	IMateriaSource* src = new MateriaSource();
	src->learnMateria(new Ice());
	src->learnMateria(new Cure());

	ICharacter* me = new Character("me");

	AMateria* tmp;
	tmp = src->createMateria("ice");
	me->equip(tmp);
	tmp = src->createMateria("cure");
	me->equip(tmp);

	ICharacter* bob = new Character("bob");

	me->use(0, *bob);
	me->use(1, *bob);

	delete bob;
	delete me;
	delete src;
}

int main()
{
	std::cout << "===== 1. Subject test =====" << std::endl;
	subjectTest();

	std::cout << std::endl << "===== 2. Full inventory (5th equip does nothing) =====" << std::endl;
	{
		MateriaSource src;
		src.learnMateria(new Ice());
		src.learnMateria(new Cure());
		Character alice("alice");
		Character target("target");

		for (int i = 0; i < 4; i++)
			alice.equip(src.createMateria(i % 2 == 0 ? "ice" : "cure"));
		AMateria* extra = src.createMateria("ice");
		alice.equip(extra);	// inventory is full: nothing happens
		delete extra;		// still ours, so we delete it
		for (int i = 0; i < 4; i++)
			alice.use(i, target);
	}

	std::cout << std::endl << "===== 3. Unequip (we keep the address and delete it) =====" << std::endl;
	{
		MateriaSource src;
		src.learnMateria(new Ice());
		Character carl("carl");
		Character target("target");

		carl.equip(src.createMateria("ice"));
		carl.use(0, target);
		AMateria* onFloor = src.createMateria("ice");
		carl.equip(onFloor);		// goes to slot 1
		carl.unequip(1);			// carl does NOT delete it
		carl.use(1, target);		// slot 1 is empty: nothing happens
		delete onFloor;				// we saved the address, so we delete it
		carl.use(0, target);		// slot 0 still works
	}

	std::cout << std::endl << "===== 4. Bad indexes and unknown type =====" << std::endl;
	{
		MateriaSource src;
		src.learnMateria(new Cure());
		Character dan("dan");

		dan.use(-1, dan);
		dan.use(4, dan);
		dan.use(2, dan);			// empty slot
		dan.unequip(10);
		AMateria* unknown = src.createMateria("fire");
		std::cout << "createMateria(\"fire\") returned "
			<< (unknown == 0 ? "0" : "something") << std::endl;
		dan.equip(unknown);			// equip(0): nothing happens
		dan.equip(src.createMateria("cure"));
		dan.use(0, dan);
	}

	std::cout << std::endl << "===== 5. Deep copy of Character =====" << std::endl;
	{
		MateriaSource src;
		src.learnMateria(new Ice());
		src.learnMateria(new Cure());
		Character original("original");
		Character target("target");
		AMateria* ice = src.createMateria("ice");
		original.equip(ice);

		Character copy(original);		// copy constructor
		Character assigned("assigned");
		assigned.equip(src.createMateria("cure"));
		assigned = original;			// operator=: old cure is deleted first

		original.unequip(0);			// original drops its ice...
		delete ice;						// ...and we delete it
		std::cout << "original uses slot 0:" << std::endl;
		original.use(0, target);		// nothing
		std::cout << "copy uses slot 0:" << std::endl;
		copy.use(0, target);			// copy still has its own ice
		std::cout << "assigned uses slot 0:" << std::endl;
		assigned.use(0, target);		// assigned too
		std::cout << "assigned name: " << assigned.getName() << std::endl;
	}
	return 0;
}