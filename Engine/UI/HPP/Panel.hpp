#pragma once

#include "UIElement.hpp"

namespace Tron
{
    class Panel final : public UIElement
    {
    public:
        Panel();

        void Render(IUIRenderer& renderer) const override;
    };
}
