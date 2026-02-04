#include "player.h"

void Player::give_player_camera(Camera *camera_given) {
    this->camera = camera_given;
}

void Player::give_player_world(std::vector<Collider> *world) {
    this->world_colliders = world;
}

Vector3 Player::get_forward() {

    Vector3 forward = {cosf(DEG2RAD * yaw), 0, sinf(DEG2RAD * yaw)};
    return Vector3Normalize(forward);
}

Vector3 Player::get_right() {

    Vector3 right = {-sinf(DEG2RAD * yaw), 0, cosf(DEG2RAD * yaw)};
    return Vector3Normalize(right);
}

void Player::get_movement_keys() {

    if (IsKeyDown(KEY_W)) fmove += walkspeed;
    if (IsKeyDown(KEY_S)) fmove -= walkspeed;
    if (IsKeyDown(KEY_A)) smove -= walkspeed;
    if (IsKeyDown(KEY_D)) smove += walkspeed;
}

void Player::update_velocity() {

    Vector3 wishvel = Vector3Add(Vector3Scale(get_forward(), fmove), Vector3Scale(get_right(), smove));
    wishvel.y = 0;

    wishspeed = Vector3Length(wishvel);
    wishdir = (wishspeed > 0.0001f) ? Vector3Scale(wishvel, 1.0f / wishspeed) : Vector3Zero();

    wishspeed = fminf(wishspeed, walkspeed);
}

void Player::jump() {

    if (IsKeyDown(KEY_SPACE) && is_grounded) {
    //if (IsKeyPressed(KEY_SPACE) && is_grounded) {
        velocity.y += jump_speed;
        is_grounded = false;
    }
}

void Player::apply_gravity() {
    velocity.y -= gravity * GetFrameTime();
}

void Player::apply_velocity() {

    const float delta_time = GetFrameTime();

    if (is_grounded) {

        float h_speed = sqrtf(velocity.x * velocity.x + velocity.z * velocity.z);
        // x^2 + z^2

        if (h_speed < 0.1f) {

            velocity.x = 0.0f;
            velocity.z = 0.0f;

        } else {

            float control = h_speed;

            if (h_speed < stop_speed) control = stop_speed;

            float total_friction = fricion + extra_friction;
            float drop = control * total_friction * delta_time;
            float new_h_speed = fmaxf(0.0f, h_speed - drop);
            float ratio = new_h_speed / h_speed;

            velocity.x *= ratio;
            velocity.z *= ratio;
        }
    }

    float current_speed = Vector3DotProduct(velocity, wishdir);
    float add_speed = wishspeed - current_speed;

    if (add_speed > 0.0f) {

        float accel_speed = accelerate * wishspeed * delta_time;

        if (!is_grounded) {

            float air_add = air_control_cap - current_speed;

            if (air_add > 0.0f) accel_speed = fminf(accel_speed, air_add);
            else
                accel_speed = 0.0f;

            float h_speed = sqrtf(velocity.x * velocity.x + velocity.z * velocity.z);

            if (h_speed > walkspeed) {

                float factor = fmaxf(0, (air_soft_limit - h_speed) / (air_soft_limit - walkspeed));
                accel_speed *= factor;
            }
        }

        accel_speed = fminf(accel_speed, add_speed);
        velocity = Vector3Add(velocity, Vector3Scale(wishdir, accel_speed));
    }

    is_grounded = false;
    extra_friction = 0.0f;
}

void Player::apply_collision() {

    const float delta_time = GetFrameTime();
    const float sub_delta = delta_time / sub_steps;

    for (int step = 0; step < sub_steps; ++step) {

        Vector3 sub_movement = Vector3Scale(velocity, sub_delta);
        Vector3 proposed_pos = Vector3Add(collider.pos, sub_movement);

        collider.pos = proposed_pos;

        for (auto &single_collider : *world_colliders) {

            MTV mtv;

            /* this checks for all of the colliders in the world, even those too far away to ever colide with in the current frame, no optimizations at all */
            if (check_collision_collider(collider, single_collider, &mtv)) {

                Vector3 normal = Vector3Normalize(mtv.axis);
                Vector3 translation = Vector3Scale(normal, mtv.depth);

                Vector3 to_player = Vector3Subtract(proposed_pos, single_collider.pos);
                if (Vector3DotProduct(to_player, normal) < 0.0f) {
                    translation = Vector3Negate(translation);
                    normal = Vector3Negate(normal);
                }

                proposed_pos = Vector3Add(proposed_pos, translation);

                extra_friction += single_collider.friction;

                if (normal.y > cos(45.0f)) {
                    is_grounded = true;

                } else {
                    is_grounded = false;
                }

                float dot = Vector3DotProduct(velocity, normal);

                if (dot < 0.0f) {
                    velocity = Vector3Subtract(velocity, Vector3Scale(normal, dot));
                }
            }
        }

        collider.pos = proposed_pos;
    }
}

void Player::update_camera() {

    Vector2 mouse_delta = GetMouseDelta();

    yaw += mouse_delta.x * mouse_sens;

    pitch -= mouse_delta.y * mouse_sens;
    pitch = Clamp(pitch, -89, 89);

    Vector3 cam_dir = {
        cosf(DEG2RAD * pitch) * cosf(DEG2RAD * yaw),
        sinf(DEG2RAD * pitch),
        cosf(DEG2RAD * pitch) * sinf(DEG2RAD * yaw),
    };

    /* ^ this is simpler than whatever im doing on my main project, idk why i didnt try this before */

    camera->position = {
        collider.pos.x,
        collider.pos.y + collider.size.y * 0.5f, /* set it at the top of player collider */
        collider.pos.z};

    camera->target = Vector3Add(camera->position, cam_dir);
}

void Player::update() {

    get_movement_keys();
    update_velocity();
    jump();
    apply_gravity();
    apply_velocity();
    apply_collision();
    update_camera();

    smove = 0.0f;
    fmove = 0.0f;
    wishspeed = 0;
    wishdir = {0, 0, 0};
}
