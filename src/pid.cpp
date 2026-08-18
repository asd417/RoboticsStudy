#include <cmath>
#include <cstdio>

// really simple PID controller demonstration
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_win32.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>

struct State
{
    float x;
    float kp; // proportional gain
};

float error(float target, float current)
{
    return target - current;
}

// set point
float proportional(State &state, float sp)
{
    // instantaneous process error
    return error(sp, state.x) * state.kp + state.x;
}

int main()
{
    State state{};
    state.x = 100.0f;
    state.kp = 0.1f;
    float target = 3.4f;
    float sigma = 0.1f;
    while (fabsf(error(target, state.x)) > sigma)
    {
        state.x = proportional(state, target);
        printf("x: %.4f \n", state.x);
    }

    return 0;
}