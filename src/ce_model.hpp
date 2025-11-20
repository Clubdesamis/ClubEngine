#pragma once

#include "ce_device.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

//std
#include <vector>

namespace ce
{
	class CeModel
	{
		public:

			struct Vertex
			{
				glm::vec2 position;
				glm::vec3 color;

				static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
				static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();
			};

			CeModel(CeDevice& device, const std::vector<Vertex>& vertices);
			~CeModel();

			CeModel(const CeModel &) = delete;
			CeModel &operator=(const CeModel &) = delete;

			void bind(VkCommandBuffer commandBuffer);
			void draw(VkCommandBuffer commandBuffer);

		private:
			CeDevice& ceDevice;
			VkBuffer vertexBuffer;
			VkDeviceMemory vertexBufferMemory;
			uint32_t vertexCount;

			void createVertexBuffers(const std::vector<Vertex>& vertices);
	};
}