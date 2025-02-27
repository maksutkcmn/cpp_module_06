#pragma once

#include <iostream>
#include <stdint.h>

typedef struct Data {
	int			i;
	std::string	s;
}			Data;

class	Serializer {
	private:
		Serializer();

	public:
		~Serializer();
		Serializer(const Serializer& other);
		Serializer&	operator=(const Serializer& other);
		static uintptr_t	serialize(Data* ptr);
		static Data*	deserialize(uintptr_t raw);
};
