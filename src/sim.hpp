#pragma once

namespace Robo
{
class FirstOrderSystem
{
    FirstOrderSystem() = default;
    ~FirstOrderSystem() = default;
    float getProcessVariable()
    {
        return processVariable;
    };
    float step(float dt) {

    };

  private:
    float processVariable = 0.0f;
};
} // namespace Robo