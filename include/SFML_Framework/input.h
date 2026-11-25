#pragma once

#include <algorithm>
#include <iterator>
#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/System/Vector2.hpp>

class Input {
private:
	struct Mouse {
		sf::Vector2i pos;
		bool clickDown[5]{ false };
		bool clickPressed[5]{ false };
		float wheelDelta = 0.f;
	};
public:
	Input() {
		mouse.pos.x = 0;
		mouse.pos.y = 0;
	}

	inline void update() {
		std::fill(std::begin(mouse.clickPressed), std::end(mouse.clickPressed), false);
		std::fill(std::begin(pressedKeys), std::end(pressedKeys), false);
		mouse.wheelDelta = 0.f;
	}

	//Functions for setting key as pressed, released and checking current state. 
	inline void setKeyDown(sf::Keyboard::Key _key) {

		int inputKey = static_cast<int>(_key);
		if (inputKey < 0 || inputKey >= 256) return;
		if (!keys[inputKey]) {
			pressedKeys[inputKey] = true;
			keys[inputKey] = true;
		}
	}

	inline void setKeyUp(sf::Keyboard::Key _key) {
		int inputKey = static_cast<int>(_key);
		if (inputKey < 0 || inputKey >= 256) return;
		if (keys[inputKey]) {
			keys[inputKey] = false;
		}
	}

	inline bool isKeyDown(sf::Keyboard::Key _key) {
		int inputKey = static_cast<int>(_key);
		return (inputKey < 0 || inputKey >= 256) ? false : keys[inputKey];
	}

	inline bool isPressed(sf::Keyboard::Key _key) {
		int inputKey = static_cast<int>(_key);
		return (inputKey < 0 || inputKey >= 256) ? false : pressedKeys[inputKey];
	}

	inline void setMouseX(int lx) {
		mouse.pos.x = lx;
	}

	inline void setMouseY(int lx) {
		mouse.pos.y = lx;
	}

	//Functions are mouse input, including getting snd settig current position and mouse button presses
	inline void setMousePosition(const sf::Vector2i& pos) {
		mouse.pos = pos;
	}

	inline void setMouseWheelDelta(float delta) {
		mouse.wheelDelta = delta;
	}

	inline const sf::Vector2i& getMousePos() {
		return mouse.pos;
	}

	inline int getMouseX() {
		return mouse.pos.x;
	}

	inline int getMouseY() {
		return mouse.pos.y;
	}

	inline float getMouseWheelDelta() {
		return mouse.wheelDelta;
	}

	inline void setMouseButtonDown(sf::Mouse::Button button) {
		int buttonVal = static_cast<int>(button);
		if (!mouse.clickDown[buttonVal]) mouse.clickPressed[buttonVal] = true;
		mouse.clickDown[buttonVal] = true;
	}

	inline void setMouseButtonUp(sf::Mouse::Button button) {
		int buttonVal = static_cast<int>(button);
		mouse.clickDown[buttonVal] = false;
	}

	inline bool isMouseButtonDown(sf::Mouse::Button button) {
		int buttonVal = static_cast<int>(button);
		return mouse.clickDown[buttonVal];
	}

	inline bool isMouseButtonPressed(sf::Mouse::Button button) {
		int buttonVal = static_cast<int>(button);
		return mouse.clickPressed[buttonVal];
	}

private:

	// Array of booleans representing keys (pressed = true, released = false)
	bool keys[256]{ false };
	bool pressedKeys[256]{ false };
	// Mouse variable
	Mouse mouse;
};