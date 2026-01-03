#pragma once
#include "gameobject.h"
#include "graphics.h"

class Enemy : public GameObject, public Collidable {
	float posX, posY;
	float speed;
	float size;
	float rotation; 
	bool active = true;
	graphics::Brush brush; 
public:
	void update() override;
	void draw() override;
	void init() override;
	bool isActive() { return active; }
	Disk getCollisionHull() const override;
	Enemy(const class Game& mygame);
	~Enemy();
};