#pragma once
#include "gameobject.h"
#include "config.h"

class Player : public GameObject, public Collidable {
	float speed = 10.0f;
	//position
	float posX = CANVAS_WIDTH / 2, posY = CANVAS_HEIGHT / 2;
	//scale position
	float height = 1.0f;
	float life = 1.0f;
public:
	Player(const class Game& mygame);
	void update() override;
	void draw() override;
	void init() override;
	float getPosX() { return posX; }
	float getPosY() { return posY; }
	Disk getCollisionHull() const override;
	float getRemainingLife() const { return life; };
	void drainLife(float amount) { life = std::max<float>(0.0f, life - amount); }
};