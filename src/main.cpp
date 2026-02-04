#include <math.h>
#include <stdio.h>
#include <time.h>
#include <vector>

#include "../raylib/raylib.h"
#include "../raylib/raymath.h"
#include "../raylib/rlgl.h"

#include "collision.h"
#include "player.h"

#define RANDOM_CUBES 5

int main() {

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 600, "master star one");
    SetTargetFPS(500); // kind of arbitraty value, just for testing
    DisableCursor();

    Camera camera = {};
    camera.position = {0, 0, 0};
    camera.target = {1, 1, 1};
    camera.up = {0, 1, 0};
    camera.fovy = 90.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    srand(time(NULL));

    Player player;
    player.give_player_camera(&camera);
    player.collider.size = {10, 20, 10};
    player.collider.pos = {0, 10, 0};
    player.collider.populate();
    player.collider.apply_rotation(MatrixIdentity());

    std::vector<Collider> world;

    /* floor plate */
    Collider floor;
    floor.size = {5000, 0.1f, 5000}; /* <-- support for really thin colliders */
    floor.pos = {0, -1.05f, 0};
    floor.is_floor = true;           /* <-- example specific */
    floor.populate();
    floor.apply_rotation(MatrixIdentity()); /* <-- this is in the constructor, no need to do this here */

    world.push_back(floor);

    player.give_player_world(&world);

    /* random geometry laying around the world */

    for (size_t i = 0; i < RANDOM_CUBES; ++i) {

        Collider cube;

        cube.size = {
            (float)(rand() % 200 + 10) / 10.0f,
            (float)(rand() % 200 + 10) / 10.0f,
            (float)(rand() % 200 + 10) / 10.0f};

        cube.pos = {
            (float)(rand() % 2700) / 10.0f - 137.5f,
            cube.size.y * 0.5f,
            (float)(rand() % 2700) / 10.0f - 137.5f};

        cube.populate();
        cube.apply_rotation(MatrixRotateY((DEG2RAD * (rand() % 45))));
        /*                              ^   for some reason this is in the y axis */
        world.push_back(cube);
    }

    Collider ramp;
    ramp.size = {80, 10, 160};
    float ramp_angle = DEG2RAD * 145.0f;
    ramp.angle = ramp_angle;
    Matrix ramp_rot = MatrixRotateX(ramp_angle);
    ramp.pos = {0, 10, -160};
    ramp.friction = 5.0f;
    ramp.populate();
    ramp.apply_rotation(ramp_rot);
    world.push_back(ramp);

    while (!WindowShouldClose()) {

        player.update();

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camera);

        for (const auto &collider : world) {
            collider.draw();
        }

        DrawGrid(20, 10);

        // draw player's hitbox
        DrawCubeWires(player.collider.pos,
                      player.collider.size.x,
                      player.collider.size.y,
                      player.collider.size.z,
                      GREEN);

        EndMode3D();

        DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2, 2.0f, BLACK);
        // dot in the middle of the screen for visual clarity

        DrawFPS(10, 10);

        float total_friction = player.fricion + player.extra_friction;
        DrawText(TextFormat("Total Friction: %.2f", total_friction), 10, 70, 20, BLACK);
        DrawText(TextFormat("Pos: %.1f %.1f %.1f", player.collider.pos.x, player.collider.pos.y, player.collider.pos.z), 10, 100, 20, BLACK);
        DrawText(TextFormat("Vel: %.2f {%.2f %.2f %.2f}", Vector3Length(player.velocity), player.velocity.x, player.velocity.y, player.velocity.z), 10, 120, 20, BLACK);
        DrawText(TextFormat("Grounded: %d", player.is_grounded), 10, 140, 20, BLACK);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
