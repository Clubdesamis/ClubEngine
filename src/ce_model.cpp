#include "ce_model.hpp"
#include "ce_device.hpp"

//std
#include <cassert>
#include <cstring>

namespace ce
{
	CeModel::CeModel(CeDevice& device, const std::vector<Vertex>& vertices) : ceDevice{device}
	{
		createVertexBuffers(vertices);
	}

	CeModel::~CeModel()
	{
		vkDestroyBuffer(ceDevice.device(), vertexBuffer, nullptr);
		vkFreeMemory(ceDevice.device(), vertexBufferMemory, nullptr);
	}

	void CeModel::createVertexBuffers(const std::vector<Vertex>& vertices)
	{
		vertexCount = static_cast<uint32_t>(vertices.size());
		//On peut pas faire un plan avec deux points hein
		assert(vertexCount >= 3 && "Vertex count must be at least 3");
		//Taille requise pour stocker chaque vertex du modele
		VkDeviceSize bufferSize = sizeof(vertices[0]) * vertexCount;
		ceDevice.createBuffer(
			bufferSize, 
			VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, 
			VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 
			vertexBuffer, 
			vertexBufferMemory);
		
		void* data;
		//Dans le fond on map de la memoire qui est "linked" avec un buffer dans le GPU et sera updated avec la memoire dans la ram
		//On copie ensuite les vertices dans cette plage memoire
		vkMapMemory(ceDevice.device(), vertexBufferMemory, 0, bufferSize, 0, &data);
		memcpy(data, vertices.data(), static_cast<size_t>(bufferSize));
		vkUnmapMemory(ceDevice.device(), vertexBufferMemory);
	}

	void CeModel::bind(VkCommandBuffer commandBuffer)
	{
		VkBuffer buffers[] = {vertexBuffer};
		VkDeviceSize offsets[] = {0};
		vkCmdBindVertexBuffers(commandBuffer, 0, 1, buffers, offsets);
	}

	void CeModel::draw(VkCommandBuffer commandBuffer)
	{
		vkCmdDraw(commandBuffer, vertexCount, 1, 0, 0);
	}

	std::vector<VkVertexInputBindingDescription> CeModel::Vertex::getBindingDescriptions()
	{
		std::vector<VkVertexInputBindingDescription> bindingDescriptions(1);
		bindingDescriptions[0].binding = 0;
		bindingDescriptions[0].stride = sizeof(Vertex);
		bindingDescriptions[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
		return bindingDescriptions;
	}

	std::vector<VkVertexInputAttributeDescription> CeModel::Vertex::getAttributeDescriptions()
	{
		std::vector<VkVertexInputAttributeDescription> attributeDescriptions(2);
		//Attribute #1: position
		attributeDescriptions[0].binding = 0;
		attributeDescriptions[0].location = 0;
		//Le R32G32 ne signifie pas qu'on stocke une valeur R et G mais simplement qu'on a besoin de l'espace pour deux floats xd
		attributeDescriptions[0].format = VK_FORMAT_R32G32_SFLOAT;
		attributeDescriptions[0].offset = offsetof(Vertex, position);
		
		//Attribute #2: color
		attributeDescriptions[1].binding = 0;
		attributeDescriptions[1].location = 1;
		attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[1].offset = offsetof(Vertex, color);


		return attributeDescriptions;

	}
}