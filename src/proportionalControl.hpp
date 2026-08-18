#pragma once

#include "grapher.hpp"

namespace Robo
{
struct State
{
    float processVariable = 0;
    float kp = 0.1; // proportional gain
    float setPoint = 10;
    float tolerance = 0.01f;
};
class ProportionalControl : public Grapher
{
  public:
    ProportionalControl() : Grapher()
    {
        name = "Proportional Control";
        setScale(-0.1f,11);
    }
    
    void tick() override
    {
        if (fabsf(error(state.setPoint, state.processVariable)) > state.tolerance)
        {
            state.processVariable = proportional();
        }
        AddDataPoint(state.processVariable);
    }

  private:
    State state = {};
    void drawUI() override
    {
        ImGui::SliderFloat("Set Point", &state.setPoint, 0.1f, 10.0f);
        ImGui::SliderFloat("Kp", &state.kp, 0.01f, 2.0f, "%.4f", ImGuiSliderFlags_Logarithmic);
    }

    float error(float target, float current)
    {
        return target - current;
    }

    // set point 
    float proportional()
    {
        // instantaneous process error
        return error(state.setPoint, state.processVariable) * state.kp + state.processVariable;
    }
};
} // namespace Robo