#ifndef PLAYER_H
#define PLAYER_H

#include "../raylib/raylib.h"
#include "../raylib/raymath.h"
#include "../raylib/rlgl.h"

#include "collision.h"

#include <vector>


class Player {

  public:
    Camera *camera;
    float yaw = -90;
    float pitch = 0.0f;
    float mouse_sens = 0.1f;
    void give_player_camera(Camera *camera_given);


    std::vector<Collider> *world_colliders;
    void give_player_world(std::vector<Collider> *world);


    Collider collider;
    Vector3 velocity = {0, 0, 0};
    bool is_grounded = false;
    float extra_friction = 0.0f;

    float fmove = 0;
    float smove = 0;
    float wishspeed = 0;
    Vector3 wishdir = {};

    float walkspeed = 50.0f;
    float accelerate = 10.0f;
    float fricion = 10.0f;
    float stop_speed = 25.0f;
    float gravity = 80.0f;
    float jump_speed = 35.0f;
    float air_control_cap = 30.0f;
    float air_soft_limit = 100.0f; // how fast we can get from bhopping

    /* steps in the collision check -> makes it more robust and less likely to do tunneling on higher speeds */
    const int sub_steps = 10;
    /* allows you to walk up up to 45º ramps without sliding down, you're still able to climp on greater angles, but you cant stand still on them */
    const float ground_threshold = cosf(45.0f);


    Vector3 get_forward();
    Vector3 get_right();


    void get_movement_keys();
    void update_velocity();
    void jump();
    void apply_gravity();
    void apply_velocity();
    void apply_collision();

    void update_camera();
    void update();

};

#endif
