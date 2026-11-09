#pragma once

#include <algorithm>
#include <iterator>
#include <SFML/System/Vector2.hpp>

class Input {
private:
	struct Mouse {
		sf::Vector2i pos;
		bool clickDown[5]{ false };
		bool clickPressed[5]{ false };
	};
public:
	Input() {
		mouse.pos.x = 0;
		mouse.pos.y = 0;
	}

	inline void update() {
		std::fill(std::begin(mouse.clickPressed), std::end(mouse.clickPressed), false);
		std::fill(std::begin(pressedKeys), std::end(pressedKeys), false);
	}

	//Functions for setting key as pressed, released and checking current state. 
	inline void setKeyDown(int key) {
		if (key < 0 || key >= 256) return;
		if (!keys[key]) {
			pressedKeys[key] = true;
			keys[key] = true;
		}
	}

	inline void setKeyUp(int key) {
		if (key < 0 || key >= 256) return;
		if (keys[key]) {
			keys[key] = false;
		}
	}

	inline bool isKeyDown(int key) {
		return (key < 0 || key >= 256) ? false : keys[key];
	}

	inline bool isPressed(int key) {
		return (key < 0 || key >= 256) ? false : pressedKeys[key];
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

	inline const sf::Vector2i& getMousePos() {
		return mouse.pos;
	}

	inline int getMouseX() {
		return mouse.pos.x;
	}

	inline int getMouseY() {
		return mouse.pos.y;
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