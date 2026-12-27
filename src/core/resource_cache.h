#pragma once

#include <filesystem>
#include <memory>
#include <string>
#include <unordered_map>

namespace ethyn
{
    // Only observes the resources: they live as long as the handles sharing them.
    template <class Resource>
    class ResourceCache
    {
    public:
        template <class Loader>
        std::shared_ptr<const Resource> get(const std::string& path, Loader&& load)
        {
            const std::string key = std::filesystem::absolute(path).lexically_normal().string();

            if (std::shared_ptr<const Resource> resource = resources_[key].lock())
                return resource;

            std::shared_ptr<const Resource> resource = load();
            resources_[key] = resource;
            return resource;
        }

    private:
        std::unordered_map<std::string, std::weak_ptr<const Resource>> resources_;
    };
}
