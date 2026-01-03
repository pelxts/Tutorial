#include "enemy.h"
#include "graphics.h"
#include "config.h"
#include "util.h"
#include "game.h"

void Enemy::update()
{
	posX -= speed * graphics::getDeltaTime();
	rotation += 0.05f * graphics::getDeltaTime();
	rotation = fmodf(rotation, 360);

	if (posX < -size) {
		active = false;
	}
}

void Enemy::draw()
{
	graphics::setOrientation(rotation);

	brush.texture = std::string(ASSET_PATH) + "asteroid_shadow.png";
	brush.fill_opacity = 0.5f;
	graphics::drawRect(posX-10, posY+15, size, size, brush);
	
	brush.fill_opacity = 1.0f;
	brush.texture = std::string(ASSET_PATH) + "asteroid.png";
	graphics::drawRect(posX, posY, size, size, brush);

	graphics::resetPose();

	if (game.getDebugMode()) {
		graphics::Brush br;
		br.outline_opacity = 1.0f;
		br.texture = "";
		br.gradient = false;
		br.fill_color[0] = 1.0f;
		br.fill_color[1] = 0.3f;
		br.fill_color[2] = 0.3f;
		br.fill_opacity = 0.3f;
		Disk hull = getCollisionHull();
		graphics::drawDisk(hull.cx, hull.cy, hull.radius, br);

	}
}

void Enemy::init()
{
	speed = 0.3f;
	size = 50 + 100 * rand0to1();
	rotation = 360 * rand0to1();
	posX = CANVAS_WIDTH + 1.1f * size;
	posY = CANVAS_HEIGHT * rand0to1();
	brush.outline_opacity = 0.0f;
}

Disk Enemy::getCollisionHull() const
{
	Disk disk;
	disk.cx = posX;
	disk.cy = posY;
	disk.radius = size*0.45f;
	return disk;
}

Enemy::Enemy(const Game& mygame)
	: GameObject(mygame)
{
	init();
}

Enemy::~Enemy()
{
}
