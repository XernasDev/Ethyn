#include <ethyn/rendering/model.h>

#include <algorithm>
#include <array>
#include <span>
#include <stdexcept>

#include "core/load_error.h"
#include "core/require_window.h"
#include "core/resource_cache.h"
#include "rendering/constants.h"
#include "rendering/model_access.h"
#include "rendering/shader_access.h"

namespace ethyn
{
    struct Model::Data
    {
        explicit Data(const ::Model& loadedModel) : model(loadedModel) {}

        ~Data()
        {
            if (IsWindowReady()) UnloadModel(model);   // closing the window already freed it
        }

        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;

        // raylib gives one empty mesh to an .obj file without any face, even when it is not a model at all.
        bool hasVertices() const
        {
            return std::ranges::any_of(std::span(model.meshes, model.meshCount), [](const Mesh& mesh) { return mesh.vertexCount > 0; });
        }

        ::Model model;
    };

    namespace
    {
        template <class T>
        auto* copyForRaylib(const std::vector<T>& values)
        {
            using Element = std::conditional_t<std::is_same_v<T, unsigned short>, unsigned short, float>;
            const std::size_t bytes = values.size() * sizeof(T);

            auto* copy = static_cast<Element*>(MemAlloc(static_cast<unsigned int>(bytes)));
            std::copy_n(reinterpret_cast<const Element*>(values.data()), bytes / sizeof(Element), copy);
            return copy;
        }
    }

    std::expected<Model, Error> Model::load(const std::string& path)
    {
        requireWindow("Model");

        static ResourceCache<Data> models;

        const auto data = models.get(path, [&] -> Loaded<Data>
        {
            const auto loaded = std::make_shared<const Data>(FileExists(path.c_str()) ? LoadModel(path.c_str()) : ::Model{});
            if (!loaded->hasVertices())
                return loadError("ethyn::Model: failed to load '" + path + "'");

            return loaded;
        });
        if (!data) return std::unexpected(data.error());

        Model model;
        model.data_ = *data;
        return model;
    }

    Model Model::plane(float width, float depth, int subdivisions)
    {
        requireWindow("Model");
        if (subdivisions < 1 || subdivisions > maxPlaneSubdivisions)
            throw std::invalid_argument("ethyn::Model: a plane has from 1 to 255 subdivisions");

        return ModelAccess::fromMesh(GenMeshPlane(width, depth, subdivisions, subdivisions));
    }

    Model Model::cube(float size)
    {
        requireWindow("Model");
        return ModelAccess::fromMesh(GenMeshCube(size, size, size));
    }

    Model Model::sphere(float radius)
    {
        requireWindow("Model");
        return ModelAccess::fromMesh(GenMeshSphere(radius, sphereSegments, sphereSegments));
    }

    const ::Model& ModelAccess::raylibModel(const Model& model)
    {
        return model.data_->model;
    }

    void ModelAccess::drawMesh(const Mesh& mesh, const Shader& shader, const Matrix& matrix)
    {
        std::array<MaterialMap, raylibMaterialMaps> noMaps{};
        ::Material material{};
        material.shader = toRaylib(shader);
        material.maps   = noMaps.data();

        DrawMesh(mesh, material, matrix);
    }

    Model ModelAccess::fromMesh(const Mesh& mesh)
    {
        Model model;
        model.data_ = std::make_shared<const Model::Data>(LoadModelFromMesh(mesh));
        return model;
    }

    Model ModelAccess::fromGeometry(const Geometry& geometry)
    {
        requireWindow("Model");

        Mesh mesh{};
        mesh.vertexCount   = static_cast<int>(geometry.positions.size());
        mesh.triangleCount = static_cast<int>(geometry.indices.size() / 3);
        mesh.vertices      = copyForRaylib(geometry.positions);
        mesh.normals       = copyForRaylib(geometry.normals);
        mesh.texcoords     = copyForRaylib(geometry.uvs);
        mesh.indices       = copyForRaylib(geometry.indices);

        UploadMesh(&mesh, false);
        return fromMesh(mesh);
    }
}
