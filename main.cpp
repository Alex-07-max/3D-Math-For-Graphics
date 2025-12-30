#include <SDL3/SDL.h>
#include <cmath>
#include <iostream>
#include "Vector3.h"
#include "Vector4.h"
#include "Mat4.h"
#include "NonMemberFunctions.h"

// Cube vertices
Vector4 cube[8] = {
    { -1, -1, -1, 1 }, { 1, -1, -1, 1 },
    { 1,  1, -1, 1 }, { -1, 1, -1, 1 },
    { -1, -1,  1, 1 }, { 1, -1,  1, 1 },
    { 1,  1,  1, 1 }, { -1, 1,  1, 1 }
};

// Cube edges (pairs of vertex indices)
int edges[12][2] = {
    {0,1},{1,2},{2,3},{3,0}, // bottom face
    {4,5},{5,6},{6,7},{7,4}, // top face
    {0,4},{1,5},{2,6},{3,7}  // vertical edges
};
///camera setup
struct CameraTransform
{
    Vector3 position = Vector3(0,0,5);
    Vector3 forward = Vector3(0,0,-1);
    Vector3 up = Vector3(0,1,0);
    Vector3 velocity = Vector3(0,0,0);
};

Vector3 cameraForwardFromYawPitch(float yaw, float pitch)
{
    Vector3 forward;
    forward.x = cos(pitch) * sin(yaw);
    forward.y = sin(pitch);
    forward.z = -cos(pitch) * cos(yaw);
    forward.normalize();
    return forward;
}

void CameraFPSDLHandling(SDL_Event& event, CameraTransform& cam, Vector3& cameraPos, Vector3& cameraForward, Vector3& cameraUp)
{
    const float cameraSpeed = 0.1f;


    const bool* state = SDL_GetKeyboardState(nullptr);

    if (state[SDL_SCANCODE_W]) {
        // Move forward
        cameraPos += cameraForward * cameraSpeed;
    }
    if (state[SDL_SCANCODE_S]) {
        // Move backward
        cameraPos -= cameraForward * cameraSpeed;
    }
    if (state[SDL_SCANCODE_A]) {
        // Move left
        Vector3 right = crossProduct(cameraForward, cameraUp);
        right.normalize();
        cameraPos -= right * cameraSpeed;
    }
    if (state[SDL_SCANCODE_D]) {
        // Move right
        Vector3 right = crossProduct(cameraForward, cameraUp);
        right.normalize();
        cameraPos += right * cameraSpeed;
    }
    if (state[SDL_SCANCODE_Q]) {
        // Move up
        cameraPos += cameraUp * cameraSpeed;
    }
    if (state[SDL_SCANCODE_E]) {
        // Move down
        cameraPos -= cameraUp * cameraSpeed;
    }
}

int main() {
    const int width = 800;
    const int height = 600;

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("3D Cube", width, height, SDL_WINDOW_RESIZABLE);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetWindowRelativeMouseMode(window, true);

    bool running = true;
    SDL_Event event;

    // Model matrix
    Mat4 S = Mat4::scale(1,1,1);
    Mat4 Rx = Mat4::rotateX(M_PI/6); // rotate a bit
    Mat4 Ry = Mat4::rotateY(M_PI/6);
    Mat4 Rz = Mat4::rotateZ(M_PI/6);
    Mat4 T = Mat4::translate(0,0,0);

    Mat4 M = T * Rz * Ry * Rx * S;



    CameraTransform cam;
    Vector3 cameraPos(cam.position);
    Vector3 cameraForward(cam.forward);
    Vector3 cameraUp(cam.up);


    // Projection matrix
    Mat4 P = Mat4::perspective(
        60.0f * M_PI / 180.0f, // FOV
        float(width)/height,    // aspect
        0.1f,                   // near
        100.0f                  // far
    );


    float t = 0.0f;
    float mouseSensitivity = 0.0022f; // radians per pixel
    const float maxPitch = M_PI / 2.0f - 0.01f;
    float yaw   = 0.0f;
    float pitch = 0.0f;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
            if (event.type == SDL_EVENT_MOUSE_MOTION) {
                if (pitch >  maxPitch) pitch =  maxPitch;
                if (pitch < -maxPitch) pitch = -maxPitch;
                float dx = (float)event.motion.xrel;
                float dy = (float)event.motion.yrel;

                yaw   += dx * mouseSensitivity;
                pitch -= dy * mouseSensitivity;
            }

        }
        CameraFPSDLHandling(event, cam, cameraPos, cameraForward, cameraUp);
        cameraForward = cameraForwardFromYawPitch(yaw, pitch);
        t += 0.01f; // animate
         // update camera position

        Mat4 T = Mat4::translate(sin(t), 0, 0);   // cube moves left/right
        Mat4 R = Mat4::rotateY(t);                // cube spins
        Mat4 Rx = Mat4::rotateX(t / 2.0f);          // cube also tilts
        Mat4 M = T * R * Rx;                     // Model matrix
        // View matrix (camera at 0,0,5)
        Mat4 V = Mat4 ::lookAt(cameraPos, cameraForward, cameraUp);
        Mat4 MVP = P * V * M;

        SDL_SetRenderDrawColor(renderer, 0,0,0,255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 0,255,0,255);

        // Transform all vertices
        Vector3 projected[8];
        for(int i=0;i<8;i++){
            Vector4 clip = MVP * cube[i];

            if (clip.w == 0) continue; // avoid divide by zero

            // Perspective divide
            Vector3 ndc(clip.x/clip.w, clip.y/clip.w, clip.z/clip.w);

            // Map to screen coordinates
            projected[i] = NormalSpace(ndc, width, height);
        }

        // Draw edges
        for(int e=0;e<12;e++){
            int i0 = edges[e][0];
            int i1 = edges[e][1];
            SDL_RenderLine(renderer,
                int(projected[i0].x), int(projected[i0].y),
                int(projected[i1].x), int(projected[i1].y)
            );
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // ~60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
