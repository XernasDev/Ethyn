#include "rendering/render_pass.h"

#include <array>
#include <utility>

#include <raymath.h>
#include <rlgl.h>

#include <ethyn/rendering/render.h>

#include "core/raylib_conversions.h"
#include "rendering/constants.h"
#include "rendering/matrices.h"
#include "rendering/model_access.h"
#include "rendering/shader_access.h"

namespace ethyn
{
    namespace
    {
        void clearDepth()
        {
            rlColorMask(false, false, false, false);
            rlClearScreenBuffers();
            rlColorMask(true, true, true, true);
        }
    }

    RenderPass::RenderPass(const Scene& scene, const Camera& camera, const std::vector<LightSource*>& lights)
        : scene_(scene),
          camera_(camera),
          view_(viewMatrix(camera)),
          previousView_(rlGetMatrixModelview()),
          previousProjection_(rlGetMatrixProjection())
    {
        for (const LightSource* light : lights)
        {
            if (!light->active || lightPositions_.size() == maxLights) continue;

            const ::Vector4 color = ColorNormalize(toRaylib(light->color));
            lightPositions_.push_back(toRaylib(light->actor().smoothTransform().position));
            lightColors_.push_back(Vector3Scale({ color.x, color.y, color.z }, light->intensity));
        }

        rlDrawRenderBatchActive();
        clearDepth();
        rlEnableDepthTest();
        rlDisableBackfaceCulling();   // A flipped or turned flat shape stays visible
        rlSetMatrixModelview(view_);
        rlSetMatrixProjection(projectionMatrix(camera));

        // Keeps the opacity of the render texture right where transparent colors overlap.
        rlSetBlendFactorsSeparate(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA, RL_ONE, RL_ONE_MINUS_SRC_ALPHA, RL_FUNC_ADD, RL_FUNC_ADD);
        rlSetBlendMode(RL_BLEND_CUSTOM_SEPARATE);
    }

    RenderPass::~RenderPass()
    {
        rlSetBlendMode(RL_BLEND_ALPHA);
        rlSetMatrixModelview(previousView_);
        rlSetMatrixProjection(previousProjection_);
        rlEnableBackfaceCulling();
        rlDisableDepthTest();
    }

    void RenderPass::draw(const Model& model, const Material& material, const Transform& transform)
    {
        drawMeshes(model, material.shader, &material, transform);
    }

    void RenderPass::draw(const Model& model, const Shader& shader, const Transform& transform)
    {
        drawMeshes(model, shader, nullptr, transform);
    }

    float RenderPass::depth(const Actor& actor) const
    {
        return Vector3Transform(toRaylib(actor.smoothTransform().position), view_).z;
    }

    float RenderPass::pixelsPerUnit() const
    {
        switch (camera_.projection.type)
        {
            case Projection::Type::Perspective:  return 0.0f;
            case Projection::Type::Orthographic: return static_cast<float>(scene_.render().height()) / camera_.projection.size;
            case Projection::Type::Screen:       return 1.0f;
        }
        std::unreachable();
    }

    void RenderPass::drawMeshes(const Model& model, const Shader& shader, const Material* material, const Transform& transform) const
    {
        const ::Model& raylibModel = toRaylib(model);
        for (int i = 0; i < raylibModel.meshCount; ++i)
        {
            ShaderInputs inputs = prepare(shader);
            if (!material || material->usesModelColors()) setModelColors(inputs, raylibModel, i);
            if (material) material->apply(inputs);

            drawMesh(raylibModel.meshes[i], raylibModel, shader, transform);
        }
    }

    ShaderInputs RenderPass::prepare(const Shader& shader) const
    {
        const int lightCount = static_cast<int>(lightPositions_.size());
        ShaderAccess::setValue(shader, "ambientLight", &scene_.ambientLight, SHADER_UNIFORM_FLOAT);
        ShaderAccess::setValue(shader, "lightCount", &lightCount, SHADER_UNIFORM_INT);
        if (lightCount > 0)
        {
            ShaderAccess::setValue(shader, "lightPositions", lightPositions_.data(), SHADER_UNIFORM_VEC3, lightCount);
            ShaderAccess::setValue(shader, "lightColors", lightColors_.data(), SHADER_UNIFORM_VEC3, lightCount);
        }

        ShaderInputs inputs = ShaderAccess::inputs(shader);
        inputs.set("baseColor", colors::white);
        inputs.set("baseTexture", Texture{});
        inputs.set("textureRepeat", Vector2{ 1.0f, 1.0f });
        return inputs;
    }

    void RenderPass::setModelColors(ShaderInputs& inputs, const ::Model& model, int meshIndex) const
    {
        const MaterialMap& map = model.materials[model.meshMaterial[meshIndex]].maps[MATERIAL_MAP_DIFFUSE];

        inputs.set("baseColor", Color{ map.color.r, map.color.g, map.color.b, map.color.a });
        if (map.texture.id != 0) ShaderAccess::setTexture(inputs, "baseTexture", map.texture.id);
    }

    void RenderPass::drawMesh(const Mesh& mesh, const ::Model& model, const Shader& shader, const Transform& transform) const
    {
        std::array<MaterialMap, raylibMaterialMaps> noMaps{};
        ::Material material{};
        material.shader = toRaylib(shader);
        material.maps   = noMaps.data();

        Matrix matrix = MatrixMultiply(model.transform, toMatrix(transform));
        if (camera_.projection.type == Projection::Type::Screen)   // Y points down there, keep models upright
            matrix = MatrixMultiply(MatrixScale(1.0f, -1.0f, 1.0f), matrix);

        DrawMesh(mesh, material, matrix);
    }
}
