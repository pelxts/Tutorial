#pragma once
#include "player.h"
#include "enemy.h"

class Game {
	// game states -----------
	typedef enum {STATUS_START, STATUS_PLAYING} status_t;
	//------------------------
	Player * player = nullptr;
	bool player_initialized = false;
	bool debug_mode = false;
	Enemy* meteorite = nullptr;
	status_t status = STATUS_START;
	void updateStartScreen();
	void updateLevelScreen();
	void drawStartScreen();
	void drawLevelScreen();
	void spawnMeteorite();
	void checkMeteorite();
	bool checkCollision();
	unsigned int window_width = WINDOW_WIDTH;
	unsigned int window_height = WINDOW_HEIGHT;
public:
	void update();
	void draw();
	void init();
	void setDebugMode(bool d) { debug_mode = d; }
	bool getDebugMode() const { return debug_mode; }
	unsigned int getWindowWidth() { return window_width; };
	unsigned int getWindowHeight() { return window_height; };
	float window2canvasX(float x);
	float window2canvasY(float y);
	void setWindowDimensions(unsigned int w, unsigned int h) { window_width = w; window_height = h; }
	Game();
	~Game();
};