#pragma once

#include <expected>
#include <filesystem>
#include <memory>
#include <string>
#include <system_error>
#include <unordered_map>

#include <ethyn/core/error.h>

namespace ethyn
{
    template <class Resource>
    using Loaded = std::expected<std::shared_ptr<const Resource>, Error>;

    // Only observes the resources: they live as long as the handles sharing them.
    template <class Resource>
    class ResourceCache
    {
    public:
        template <class Loader>
        Loaded<Resource> get(const std::string& path, Loader&& load)
        {
            std::error_code invalidPath;   // Left to the loader, which fails on such a path
            const std::string key = std::filesystem::absolute(path, invalidPath).lexically_normal().string();

            if (std::shared_ptr<const Resource> resource = resources_[key].lock())
                return resource;

            Loaded<Resource> resource = load();
            if (resource) resources_[key] = *resource;
            return resource;
        }

    private:
        std::unordered_map<std::string, std::weak_ptr<const Resource>> resources_;
    };
}
