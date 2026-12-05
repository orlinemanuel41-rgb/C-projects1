#include<stdlib.h>
#include<stdio.h>
#include<raylib.h>
#include<raymath.h>

typedef enum {
NORMAL,
BIG,
POWER
} PlayerState;

typedef enum {
CHESTNUT,
GREENSOLDIER,
CARAPACE,
CRIMSONFUNGI,
FLAMEBLOOM
} EntityType;

typedef struct {
Rectangle PlayerCol;
bool DidJump;
double Xspeed;
double Yspeed;
double Xaccel;
double Yaccel;
bool DidCollideX;
bool DidCollideY;
bool IsRunning;
PlayerState state;
int SpriteState; //if i don't forget this will be so given the number a different sprite so i have animations
} player;

typedef struct {
Rectangle EntityCol;
double Xspeed;
double Yspeed;
double Xaccel;
double Yaccel;
bool DidCollideX;
bool DidCollideY;
EntityType EntityType;
int SpriteState; //exact same here
} Entity;

void DrawEntity(Entity Entity, Texture2D texture, int mode) {
  if (mode == 0) {
    if (Entity.EntityType == CHESTNUT) {
      DrawRectangleRec(Entity.EntityCol, BROWN);
    } else if (Entity.EntityType == GREENSOLDIER) {
      DrawRectangleRec(Entity.EntityCol, GREEN); 
    } else if (Entity.EntityType == CARAPACE) {
      DrawRectangleRec(Entity.EntityCol, Fade(GREEN, 0.5f)); 
    } else if (Entity.EntityType == CRIMSONFUNGI) {
      DrawRectangleRec(Entity.EntityCol, Fade(RED, 0.5f)); 
    } else if (Entity.EntityType == FLAMEBLOOM) {
      DrawRectangleRec(Entity.EntityCol, Fade(RED, 0.875f)); 
    } else { DrawRectangleRec(Entity.EntityCol, PURPLE); } 
  }  else if (mode == 1) {
    Rectangle source = (Rectangle){0.0f, 0.0f, texture.width, texture.height};
    Vector2 origin = (Vector2){0.0f, 0.0f};

    DrawTexturePro(texture, source, Entity.EntityCol, origin, 0.0f, WHITE);
  }
}

Entity* CreateEntityArray(int size) {
  Entity* EntityArr = malloc(sizeof(Entity)*size);
  return EntityArr;
}

Entity* LoadEntity(Entity* EntityArr, Entity entity, int pos) {
  EntityArr[pos] = entity;
  return EntityArr;
}


ColBool CheckEntityCollision(Rectangle target, Entity* EntityArr, int size) {
  ColBool Collision
  Collision.Boolean = false;
  Collision.normal = (Vector2){ 0.0f, 0.0f };
  Collision.penetration = 0.0f;
  
  if (!structure) {
    return Collision;
  }

  float minPenetration = 1e9f;
  bool foundCollision = false;
  Vector2 bestNormal = { 0.0f, 0.0f };
  int BestIndex = -1;

  for (int i = 0; i <= size; i++) {
    if (CheckCollisionRecs(target, EntityArr[i])) {
       Rectangle block = EntityArr[i].EntityCol;

      float overlapX = fminf(target.x + target.width, entity.x + block.width) - fmaxf(target.x, block.x);
      float overlapY = fminf(target.y + target.height, block.y + block.height) - fmax(target.y, block.y);

      if (overlapX > 0.0f && overlapY > 0.0f) { 
        float currentPenetration;
	Vector2 currentNormal = { 0.0f, 0.0f };
      } else {
        currentPenetration = overlapY;
	currentNormal.y = (target.y + target.height / 2.0f <block.y + block.height / 2.0f) ? -1.0f : 1.0f;
      }
      if (!foundCollision || currentPenetration < minPenetration) {
        minPenetration = currentPenetration;
	bestNormal = currentNormal;
	bestIndex = i;
	foundCollision = true;
      }
    }
  }
  if (foundCollision) {
    Collision.boolean = true;
    Collision.penetration = (double)minPenetration;
    Collision.normal = bestNormal;
    Collision.BlockIndex = bestIndex;
    //if you wonder i did it like this and not by the grid is because there will not be even close as many entities as blocks, so it is an Overkill checking by blocks
  }
  return Collision;
}
