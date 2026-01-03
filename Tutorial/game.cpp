#include "game.h"
#include "graphics.h"
#include "config.h"

void Game::updateStartScreen()
{
	if (graphics::getKeyState(graphics::SCANCODE_RETURN))
		status = STATUS_PLAYING;

	graphics::MouseState ms;
	graphics::getMouseState(ms);
	if (ms.button_left_pressed)
		status = STATUS_PLAYING;

}

void Game::updateLevelScreen()
{
	if (!player_initialized && graphics::getGlobalTime() > 1000) {
		player = new Player(*this);
		player_initialized = true;
	}

	if (player)
		player->update();

	checkMeteorite();
	spawnMeteorite();
	if (meteorite)
		meteorite->update();

	if (checkCollision()) {
		delete meteorite;
		meteorite = nullptr;
	}
}

void Game::drawStartScreen()
{
	// my addition... we'll see. Gave the start screen a background.
	graphics::Brush br;
	br.texture = std::string(ASSET_PATH) + "menu_image.png";
	br.outline_opacity = 0.0f;
	graphics::drawRect(CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2, CANVAS_WIDTH, CANVAS_WIDTH, br);

	br.texture = "";
	char info[40];
	sprintf_s(info, "Start Game");
	graphics::drawText(CANVAS_WIDTH*0.455, CANVAS_HEIGHT*0.55 , 30, info, br);

	graphics::MouseState ms;
	graphics::getMouseState(ms);
	br.texture = std::string(ASSET_PATH) + "cursor.png";
	graphics::drawRect(window2canvasX(ms.cur_pos_x), window2canvasY(ms.cur_pos_y), 30, 30, br);

}

void Game::drawLevelScreen()
{
	graphics::Brush br;
	br.texture = std::string(ASSET_PATH) + "space.png";
	br.outline_opacity = 0.0f;

	// draw background
	graphics::drawRect(CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2, CANVAS_WIDTH, CANVAS_WIDTH, br);

	// draw player
	if (player) {
		player->draw();
	}

	if (meteorite) {
		meteorite->draw();
	}

	// UI/Info Layer
	if (player && debug_mode) {
		char info[40];
		sprintf_s(info, "(%6.2f, %6.2f)", player->getPosX(), player->getPosY());
		graphics::drawText(30, 30, 25, info, br);
	}

	float plr_life = player ? player->getRemainingLife() : 0.0f;

	br.texture = "";
	br.outline_opacity = 0.0f;
	br.gradient = true;
	br.gradient_dir_u = 1.0f;
	br.gradient_dir_v = 0.0f;
	br.fill_color[0] = 1.0f;
	br.fill_color[1] = 0.2f;
	br.fill_color[2] = 0.2f;
	br.fill_secondary_color[0] = 1.0f * (1.0f - plr_life) + 0.2f * (plr_life);
	br.fill_secondary_color[1] = 0.2f;
	br.fill_secondary_color[2] = 0.2f * (1.0f - plr_life) + 1.0f * (plr_life);
	graphics::drawRect(CANVAS_WIDTH - 100 - ((1.0f - plr_life) * 120 / 2), 30, plr_life * 120, 25, br);

	br.outline_opacity = 1.0f;
	br.outline_width = 2.0f;
	br.gradient = false;
	br.fill_opacity = 0.0f;
	graphics::drawRect(CANVAS_WIDTH - 100, 30, 120, 25, br);
}

void Game::spawnMeteorite()
{
	if (!meteorite)
		meteorite = new Enemy(*this);	
}

void Game::checkMeteorite()
{
	if (meteorite && !meteorite->isActive()) {
		delete meteorite;
		meteorite = nullptr;
	}
}

bool Game::checkCollision()
{
	if (!player || !meteorite) {
		return false;
	}

	Disk plrDisk = player->getCollisionHull();
	Disk enmDisk = meteorite->getCollisionHull();
	float dx = plrDisk.cx - enmDisk.cx;
	float dy = plrDisk.cy - enmDisk.cy;

	if (sqrt(dx * dx + dy * dy) < plrDisk.radius + enmDisk.radius) {
		player->drainLife(0.1f);
		return true;
	} else {
		return false;
	}

}

void Game::update()
{
	if (status == STATUS_START) {
		updateStartScreen();
	}
	else if (status == STATUS_PLAYING) {
		updateLevelScreen();
	}

}

void Game::draw()
{
	if (status == STATUS_START) {
		drawStartScreen();
	}
	else if (status == STATUS_PLAYING) {
		drawLevelScreen();
	}

}

void Game::init()
{
	graphics::setFont(std::string(ASSET_PATH) + "PixelFont.ttf");
	graphics::playMusic(std::string(ASSET_PATH) + "space_track.mp3", 0.3f, true, 4000);
}

float Game::window2canvasX(float x)
{
	return x * CANVAS_WIDTH / (float)window_width;
}

float Game::window2canvasY(float y)
{
	return y * CANVAS_HEIGHT / (float)window_height;

}

Game::Game()
{
}

Game::~Game()
{
	if (player) {
		delete player;
	}
}
