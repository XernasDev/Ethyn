#pragma once

#include <vector>

#include <raylib.h>

#include <ethyn/ecs/scene.h>
#include <ethyn/rendering/camera.h>
#include <ethyn/rendering/light_source.h>
#include <ethyn/rendering/material/material.h>
#include <ethyn/rendering/model.h>

namespace ethyn
{
    // What one camera draws of the scene.
    class RenderPass
    {
    public:
        RenderPass(const Scene& scene, const Camera& camera, const std::vector<LightSource*>& lights);
        ~RenderPass();

        RenderPass(const RenderPass&) = delete;
        RenderPass& operator=(const RenderPass&) = delete;

        void draw(const Model& model, const Material& material, const Transform& transform);
        void draw(const Model& model, const Shader& shader, const Transform& transform);   // Colors and textures of the file

        float depth(const Actor& actor) const;   // Higher is nearer
        float pixelsPerUnit() const;             // 0 in perspective, where it depends on the distance

    private:
        // Without a material, keeps the colors and textures of the file.
        void drawMeshes(const Model& model, const Shader& shader, const Material* material, const Transform& transform) const;

        ShaderInputs prepare(const Shader& shader) const;
        void setModelColors(ShaderInputs& inputs, const ::Model& model, int meshIndex) const;
        void drawMesh(const Mesh& mesh, const ::Model& model, const Shader& shader, const Transform& transform) const;

        const Scene& scene_;
        const Camera& camera_;
        std::vector<::Vector3> lightPositions_;
        std::vector<::Vector3> lightColors_;
        Matrix view_;
        Matrix previousView_;
        Matrix previousProjection_;
    };
}
