#include "player.h"
#include "graphics.h"
#include "config.h"
#include "game.h"

void Player::update()
{
	if (graphics::getKeyState(graphics::SCANCODE_A)) {
		posX -= speed * graphics::getDeltaTime() / 10.0f;
	}
	if (graphics::getKeyState(graphics::SCANCODE_D)) {
		posX += speed * graphics::getDeltaTime() / 10.0f;

	}
	if (graphics::getKeyState(graphics::SCANCODE_W)) {
		posY -= speed * graphics::getDeltaTime() / 10.0f;

	}
	if (graphics::getKeyState(graphics::SCANCODE_S)) {
		posY += speed * graphics::getDeltaTime() / 10.0f;

	}

	if (graphics::getKeyState(graphics::SCANCODE_DOWN)) {
		height -= 0.05f * graphics::getDeltaTime() / 10.0f;
		if (height < 0.5f) // don't let it get too small
			height = 0.5f;

	}
	if (graphics::getKeyState(graphics::SCANCODE_UP)) {
		height += 0.05f * graphics::getDeltaTime() / 10.0f;
		if (height > 3.0f) // don't let it get too big
			height = 3.0f;
	}

	// changed the values so we dont count the bounds from the center of the object but from its edges!
	if (posX < 50.0f) posX = 50.0f; // more space for the lil glowing fire
	if (posX > CANVAS_WIDTH - 30.0f) posX = CANVAS_WIDTH - 30.0f; 
	if (posY < 30.0f) posY = 30.0f;
	if (posY > CANVAS_HEIGHT - 45.0f) posY = CANVAS_HEIGHT - 45.0f; // more space for the shadow
}

void Player::draw()
{
	float glow = 0.5f + 0.5f * sinf(graphics::getGlobalTime()/200);

	graphics::Brush br;
	br.outline_opacity = 0.0f;

	graphics::setOrientation(-90.f);
	graphics::setScale(height, height);
	br.fill_opacity = 0.5f;
	br.texture = std::string(ASSET_PATH) + "spaceship_shadow.png";
	graphics::drawRect(posX-10*height, posY+15*1.5*height, 100, 100, br);

	br.fill_opacity = 1.0f;
	br.texture = std::string(ASSET_PATH) + "spaceship.png";
	graphics::drawRect(posX, posY, 100, 100, br);

	graphics::resetPose(); // resets orientation & scale to original values


	br.texture = "";
	br.gradient = true;
	br.fill_color[0] = 1.0f; // red
	br.fill_color[1] = 0.5f + glow*0.5f; // green
	br.fill_color[2] = 0.0f; // blue
	br.fill_secondary_color[0] = 0.3f;
	br.fill_secondary_color[1] = 0.1f;
	br.fill_secondary_color[2] = 0.0f;
	br.fill_opacity = 1.0f;
	br.fill_secondary_opacity = 0.0f;

	graphics::setScale(height, height);
	graphics::drawDisk(posX-30*height, posY, 20, br);
	graphics::resetPose();

	if (game.getDebugMode()) {
		br.outline_opacity = 1.0f;
		br.texture = "";
		br.gradient = false;
		br.fill_color[0] = 0.3f;
		br.fill_color[1] = 0.3f;
		br.fill_color[2] = 1.0f;
		br.fill_opacity = 0.3f;
		Disk hull = getCollisionHull();
		graphics::drawDisk(hull.cx, hull.cy, hull.radius, br);

	}
}

void Player::init()
{
}

Disk Player::getCollisionHull() const
{
	Disk disk;
	disk.cx = posX;
	disk.cy = posY;
	disk.radius = 35.0f*height;
	return disk;	
	
}

Player::Player(const Game& mygame)
	: GameObject(mygame)
{

}
