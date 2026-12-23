/*
    This file is part of No Color Filter.
    No Color Filter is free software: you can redistribute it
    and/or modify it under the terms of the GNU General Public License
    as published by the Free Software Foundation, either version 3 of
    the License, or (at your option) any later version.
    No Color Filter is distributed in the hope that it will
    be useful, but WITHOUT ANY WARRANTY; without even the implied
    warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
    See the GNU General Public License for more details.
    You should have received a copy of the GNU General Public License
    along with No Color Filter. If not, see <https://www.gnu.org/licenses/>.
*/

// No Color Filter: removes the game's green color grading, while the screen filters of Bonus Features still work.
//
// Each stage's lighting grades the picture through a uColorCorrectFilter per viewport: a color matrix built from the
// stage's correctors, three tone curves and a gamma (RE/Game/ColorFilter.h). This plugin hooks its Draw (vfunc 9),
// which runs after Move has built the matrix, and when the screen filter in effect is the normal one, it rewrites what
// is about to be drawn: no grading at all, or only the tint removed (gray stays gray; contrast and saturation kept).
// Cutscenes turn the stage's grading off and bring a filter of their own, which gets the same treatment.
// With a screen filter selected nothing is touched, so those look as in the game. Settings in
// Play Game > Special Settings > Mods.

#include <RE/RE5.h>
#include <MTFE/MTFE.h>

#include <algorithm>
#include <cstdint>

namespace
{
    enum class Mode : std::int32_t
    {
        kNoGrading = 0,
        kNoTint = 1,
    };

    MTFE::Menu::Control EnabledToggle;
    MTFE::Menu::Control ModeList;
    std::uintptr_t OriginalDraw = 0;

    constexpr float kIdentity[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };

    void EvenGamma(void* Filter)
    {
        auto& Gamma = RE::ColorFilter::Gamma(Filter);
        const float Average = (Gamma.x + Gamma.y + Gamma.z) / 3.0f;
        Gamma.x = Gamma.y = Gamma.z = Average;
    }

    void RemoveGrading(void* Filter)
    {
        std::copy_n(kIdentity, 16, RE::ColorFilter::ColorMatrix(Filter));
        for (std::size_t Channel = 0; Channel < 3; ++Channel)
        {
            std::copy_n(RE::ColorFilter::IdentityToneCurve(), RE::ColorFilter::kToneCurveFloats, RE::ColorFilter::ToneCurve(Filter, Channel));
        }
        EvenGamma(Filter);
    }

    // Matrix rows 0..2 = R, G, B in, row 3 = offset, columns = R, G, B out (RE/Game/ColorFilter.h). A gray input g gives
    // g * (column sum of rows 0..2) + offset per channel: making those the same for the three outputs keeps gray gray.
    void RemoveTint(void* Filter)
    {
        float* M = RE::ColorFilter::ColorMatrix(Filter);
        float Sums[3];
        for (std::size_t j = 0; j < 3; ++j)
        {
            Sums[j] = M[0 * 4 + j] + M[1 * 4 + j] + M[2 * 4 + j];
        }
        const float SumAverage = (Sums[0] + Sums[1] + Sums[2]) / 3.0f;
        const float OffsetAverage = (M[12] + M[13] + M[14]) / 3.0f;
        for (std::size_t j = 0; j < 3; ++j)
        {
            const float Shift = (SumAverage - Sums[j]) / 3.0f;
            for (std::size_t i = 0; i < 3; ++i)
            {
                M[i * 4 + j] += Shift;
            }
            M[12 + j] = OffsetAverage;
        }

        float* R = RE::ColorFilter::ToneCurve(Filter, 0);
        float* G = RE::ColorFilter::ToneCurve(Filter, 1);
        float* B = RE::ColorFilter::ToneCurve(Filter, 2);
        for (std::size_t k = 0; k < RE::ColorFilter::kToneCurveFloats; ++k)
        {
            R[k] = G[k] = B[k] = (R[k] + G[k] + B[k]) / 3.0f;
        }
        EvenGamma(Filter);
    }

    void __fastcall Draw(void* Filter, void*, void* Context)
    {
        if (EnabledToggle.GetBool() && (RE::ColorFilter::IsStageColorCorrect(Filter) || RE::ColorFilter::IsCutsceneColorCorrect(Filter)) &&
            RE::ColorFilter::GetScreenFilter() == RE::ColorFilter::ScreenFilter::kNone)
        {
            if (static_cast<Mode>(ModeList.Get()) == Mode::kNoTint)
            {
                RemoveTint(Filter);
            }
            else
            {
                RemoveGrading(Filter);
            }
        }
        REL::InvokeThiscall<void>(OriginalDraw, Filter, Context);
    }

    void OnMessage(MTFE::Message* Message)
    {
        if (Message->type == MTFE_MESSAGE_GAME_INIT)
        {
            OriginalDraw = REL::Relocation<std::uintptr_t>{ RE::ColorFilter::kColorCorrectFilterVTable }.WriteVFunc(RE::ColorFilter::kDraw, &Draw);
            MTFE::Log::Info("hooked uColorCorrectFilter::Draw (vfunc {})", RE::ColorFilter::kDraw);
        }
    }
}

MTFE_PLUGIN_LOAD(const MTFE::LoadInterface* Interface)
{
    MTFE::Init(Interface);
    MTFE::Menu::SetTitle("No Color Filter");
    EnabledToggle = MTFE::Menu::AddToggle("bEnabled", "Enabled",
                                          "Removes the green color filter. The screen filters of Bonus Features still work.", true);
    ModeList = MTFE::Menu::AddList("iMode", "Mode",
                                   "No grading: the color correction is off. No tint: only the color cast goes, contrast stays.",
                                   { "No grading", "No tint" }, 0);
    MTFE::Log::Info("No Color Filter loaded");
    return MTFE::RegisterListener(OnMessage);
}
