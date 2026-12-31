#include "rendering/image_pass.h"

#include <raymath.h>
#include <rlgl.h>

#include "core/raylib_conversions.h"
#include "rendering/matrices.h"
#include "rendering/model_access.h"
#include "rendering/shader_access.h"

namespace ethyn
{
    void ImagePass::draw(const Texture& image, const Material& material, const TextureFramebuffer& destination) const
    {
        constexpr float fullLight = 1.0f;   // An image has no lamp around it, Shader::lit() leaves it as it is
        constexpr int   noLamp    = 0;

        BeginTextureMode(destination.target());
        ClearBackground(toRaylib(colors::blank));
        rlDisableColorBlend();
        rlDisableBackfaceCulling();
        rlSetMatrixModelview(MatrixIdentity());
        rlSetMatrixProjection(towardsTexture(MatrixIdentity()));

        ShaderAccess::setValue(material.shader, "ambientLight", &fullLight, SHADER_UNIFORM_FLOAT);
        ShaderAccess::setValue(material.shader, "lightCount", &noLamp, SHADER_UNIFORM_INT);
        ShaderInputs inputs = ShaderAccess::defaultInputs(material.shader);
        inputs.set("baseTexture", image);
        material.apply(inputs);

        ModelAccess::drawMesh(toRaylib(screen_).meshes[0], material.shader, MatrixIdentity());

        rlEnableBackfaceCulling();
        rlEnableColorBlend();
        EndTextureMode();
    }
}
