#include "collision.h"
#include <math.h>
#include <vector>

Collider::Collider() {
    rotation = MatrixIdentity();
    angle = 0.0f;
}

void Collider::populate() {
    half_extents = {size.x / 2, size.y / 2, size.z / 2};
}

void Collider::apply_rotation(const Matrix &rot) {
    rotation = rot;
}

float Collider::get_projection_radius(Vector3 axis) const {

    Vector3 local_x = {rotation.m0, rotation.m4, rotation.m8};
    Vector3 local_y = {rotation.m1, rotation.m5, rotation.m9};
    Vector3 local_z = {rotation.m2, rotation.m6, rotation.m10};
    return fabs(Vector3DotProduct(local_x, axis)) * half_extents.x +
           fabs(Vector3DotProduct(local_y, axis)) * half_extents.y +
           fabs(Vector3DotProduct(local_z, axis)) * half_extents.z;
}

void Collider::draw() const {

    Color color = BLUE;

    if (is_floor) color = GRAY;

    // matix fuckery to draw them not aligned correctly

    rlPushMatrix();
    rlTranslatef(pos.x, pos.y, pos.z);
    rlMultMatrixf((float *)&rotation.m0);
    DrawCube({0, 0, 0}, size.x, size.y, size.z, color);
    DrawCubeWires({0, 0, 0}, size.x, size.y, size.z, BLACK);
    rlPopMatrix(); //  <-- VERY IMPORTANT
}

bool check_collision_collider(const Collider &a, const Collider &b, MTV *mtv) {

    Vector3 a_axes[3] = {
        {a.rotation.m0, a.rotation.m4, a.rotation.m8},
        {a.rotation.m1, a.rotation.m5, a.rotation.m9},
        {a.rotation.m2, a.rotation.m6, a.rotation.m10}};

    Vector3 b_axes[3] = {
        {b.rotation.m0, b.rotation.m4, b.rotation.m8},
        {b.rotation.m1, b.rotation.m5, b.rotation.m9},
        {b.rotation.m2, b.rotation.m6, b.rotation.m10}};

    std::vector<Vector3> axes;

    for (int i = 0; i < 3; i++) {

        float len_a = Vector3Length(a_axes[i]);

        if (len_a > 0.001f) axes.push_back(Vector3Scale(a_axes[i], 1.0f / len_a));

        float len_b = Vector3Length(b_axes[i]);

        if (len_b > 0.001f) axes.push_back(Vector3Scale(b_axes[i], 1.0f / len_b));
    }

    for (int i = 0; i < 3; i++) {

        float len_a = Vector3Length(a_axes[i]);

        if (len_a < 0.001f) continue;

        for (int j = 0; j < 3; j++) {

            float len_b = Vector3Length(b_axes[j]);

            if (len_b < 0.001f) continue;

            Vector3 cross = Vector3CrossProduct(a_axes[i], b_axes[j]);
            float len_c = Vector3Length(cross);

            if (len_c > 0.001f) axes.push_back(Vector3Scale(cross, 1.0f / len_c));
        }
    }

    float min_overlap = INFINITY;
    Vector3 min_axis = {0, 0, 0};

    Vector3 delta = Vector3Subtract(b.pos, a.pos);

    for (const auto &axis : axes) {

        float a_proj = a.get_projection_radius(axis);
        float b_proj = b.get_projection_radius(axis);

        float delta_proj = fabs(Vector3DotProduct(delta, axis));
        float overlap = a_proj + b_proj - delta_proj;

        if (overlap <= 0.0f) return false;

        if (overlap < min_overlap) {

            min_overlap = overlap;
            min_axis = axis;

        }
    }


    mtv->axis = min_axis;
    mtv->depth = min_overlap;

    return true;

}
