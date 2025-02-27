#include "include/Base.hpp"
#include <cstddef>
#include <cstdlib>
#include <iostream>


int	main()
{
	srand(time(NULL));

	Base base;
	A a;
	B b;
	C c;

	Base *random = generate();
	Base *ran = generate();
	Base *gen = generate();

	identify(random);
	identify(ran);
	identify(gen);

	identify(base);
	identify(a);
	identify(b);
	identify(c);

	delete random;
	delete ran;
	delete gen;
}