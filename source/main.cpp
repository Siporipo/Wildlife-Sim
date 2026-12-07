#include <iostream>
#include <SDL3/SDL.h>

#include "classes.hpp"

int main() {
	class Game GameHandle;

	while (GameHandle.PollEvents()) {
		GameHandle.PresentWindow();
	}

	return 0;
}
