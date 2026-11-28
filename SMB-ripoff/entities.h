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
