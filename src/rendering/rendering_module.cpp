#include <ethyn/rendering/rendering_module.h>

#include "rendering/matrices.h"
#include "rendering/render_pass.h"

namespace ethyn
{
    void RenderingModule::draw(RenderPass& pass) const
    {
        const Transform transform = renderTransform(actor());
        if (material_)
            pass.draw(model, *material_, transform);
        else
            pass.draw(model, shader_, transform);
    }
}
