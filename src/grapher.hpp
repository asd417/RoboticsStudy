#pragma once
#include "imgui.h"
#include <cmath>
#include <string>

namespace Robo
{
class Grapher
{
  public:
    static constexpr int kSampleCount = 512;

    Grapher() = default;
    virtual ~Grapher() = default;
    std::string name;
    virtual void tick() = 0;
    void draw()
    {
        ImGui::Begin(name.c_str());

        // Plot only the most recent `visible` samples. The ring is not
        // contiguous once it wraps, so feed PlotLines a getter that walks it
        // rather than the raw pointer.
        RingView view{samples, (offset - visible + kSampleCount) % kSampleCount};
        ImGui::PlotLines("##trace", &Grapher::ringGetter, &view, visible, 0,
                         nullptr, scaleMin, scaleMax, ImVec2(graphSizeX, graphSizeY));

        // Wheel over the plot zooms the time axis.
        if (ImGui::IsItemHovered())
        {
            const float wheel = ImGui::GetIO().MouseWheel;
            if (wheel != 0.0f)
                setZoom((int)((float)visible * powf(0.85f, wheel)));
        }
        ImGui::SetNextItemWidth(graphSizeX);
        if (ImGui::SliderInt("##zoom", &visible, kMinVisible, kSampleCount, "%d samples"))
            setZoom(visible);

        drawUI();
        ImGui::End();
    }

  protected:
    float samples[kSampleCount] = {};
    void AddDataPoint(float x)
    {
        samples[offset] = x;
        offset = (offset + 1) % kSampleCount;
    }
    // How many of the most recent samples fill the plot. Smaller = zoomed in.
    void setZoom(int samplesVisible)
    {
        if (samplesVisible < kMinVisible)
            samplesVisible = kMinVisible;
        if (samplesVisible > kSampleCount)
            samplesVisible = kSampleCount;
        visible = samplesVisible;
    }
    virtual void drawUI() = 0;
    void setScale(float min, float max)
    {
        scaleMin = min;
        scaleMax = max;
    };
    void setSize(float x, float y)
    {
        graphSizeX = x;
        graphSizeY = y;
    }

  private:
    static constexpr int kMinVisible = 8;

    struct RingView
    {
        const float *data;
        int start;
    };
    static float ringGetter(void *data, int idx)
    {
        const RingView *v = (const RingView *)data;
        return v->data[(v->start + idx) % kSampleCount];
    }

    int offset = 0;
    int visible = kSampleCount;
    float scaleMin = -1.0f;
    float scaleMax = 1.0f;
    float graphSizeX = -1;
    float graphSizeY = 100;
};

} // namespace Robo
