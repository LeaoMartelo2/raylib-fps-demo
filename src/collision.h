#ifndef COLLISION_H_
#define COLLISION_H_

#include "../raylib/raylib.h"
#include "../raylib/raymath.h"
#include "../raylib/rlgl.h"

// minimal translation vector
struct MTV {
    Vector3 axis;
    float depth;
};

class Collider {
    // you can make some of this private, i don't really believe in that
  public:
    Vector3 pos;
    Vector3 size;
    Vector3 half_extents;
    float angle;
    Matrix rotation;
    float friction = 0.0;

    // specifically for this demo:
    bool is_floor = false;

    Collider();

    void populate();

    void apply_rotation(const Matrix &rot);

    float get_projection_radius(Vector3 axis) const;

    void draw() const;
};

// returns true if there is a collision, returns how much you have to displace not to colide anymore through mtv
bool check_collision_collider(const Collider &a, const Collider &b, MTV *mtv);

#endif
