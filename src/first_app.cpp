#include "first_app.hpp"

// std
#include <stdexcept>
#include <array>
#include <iostream>

namespace ce
{

	FirstApp::FirstApp()
	{
		loadModels();
		createPipelineLayout();
		//Est maintenant responsable de recreer le pipeline
		recreateSwapChain();
		createCommandBuffers();
	}

	FirstApp::~FirstApp()
	{
		vkDestroyPipelineLayout(ceDevice.device(), pipelineLayout, nullptr);
	}

	void FirstApp::run()
	{

		while(!ceWindow.shouldClose())
		{
			glfwPollEvents();
			drawFrame();
		}

		vkDeviceWaitIdle(ceDevice.device());
	}

	void FirstApp::makeSierpinskiTriangle(CeModel::Vertex a, CeModel::Vertex b, CeModel::Vertex c, uint32_t depth, std::vector<CeModel::Vertex>& vertices)
	{
		if(depth == 0)
		{
			vertices.push_back(a);
			vertices.push_back(b);
			vertices.push_back(c);
		}
		else
		{
			CeModel::Vertex d, e, f;
			f = {{b.position.x + abs((a.position.x - b.position.x) / 2), a.position.y + abs((b.position.y - a.position.y) / 2)}};
			d = {{a.position.x + abs((c.position.x - a.position.x) / 2), a.position.y + abs((c.position.y - a.position.y) / 2)}};
			e = {{b.position.x + abs((c.position.x - b.position.x) / 2), b.position.y}};
			
			makeSierpinskiTriangle(a, f, d, depth - 1, vertices);
			makeSierpinskiTriangle(f, b, e, depth - 1, vertices);
			makeSierpinskiTriangle(d, e, c, depth - 1, vertices);
		}
	}

	void FirstApp::loadModels()
	{
		//Triangle hardcoded xd
		std::vector<CeModel::Vertex> vertices 
		{
			{{0.0f, -1.0f}, {1.0f, 0.0f, 0.0f}},
			{{1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}},
			{{-1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}}
		};

		//Vertices générés pour le triangle de Sierpinski
		std::vector<CeModel::Vertex> stVertices = {};
		//int e = 2;
		//makeSierpinskiTriangle(vertices[0], vertices[1], vertices[2], 8, stVertices);

		ceModel = std::make_unique<CeModel>(ceDevice, vertices);
	}

	void FirstApp::createPipelineLayout()
	{
		VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
		pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
		pipelineLayoutInfo.setLayoutCount = 0;
		pipelineLayoutInfo.pSetLayouts = nullptr;
		pipelineLayoutInfo.pushConstantRangeCount = 0;
		pipelineLayoutInfo.pPushConstantRanges = nullptr;
		if(vkCreatePipelineLayout(ceDevice.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS)
		{
			throw std::runtime_error("Failed to create pipeline layout");
		}
	}

	void FirstApp::createPipeline()
	{
		assert(swapChain != nullptr && "Cannot create pipeline before swap chain");
		assert(pipelineLayout != nullptr && "Cannot create pipeline before pipeline layout");
		PipelineConfigInfo pipelineConfig{};
		CePipeline::defaultPipelineConfigInfo(pipelineConfig);
		pipelineConfig.renderPass = swapChain->getRenderPass();
		pipelineConfig.pipelineLayout = pipelineLayout;
		cePipeline = std::make_unique<CePipeline>(
			ceDevice, 
			"shaders/simple_shader.vert.spv", 
			"shaders/simple_shader.frag.spv", 
			pipelineConfig);
	}

	void FirstApp::createCommandBuffers()
	{
		commandBuffers.resize(swapChain->imageCount());
		//Soit 2 ou 3 tout dependant du present mode
		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandPool = ceDevice.getCommandPool();
		allocInfo.commandBufferCount = static_cast<uint32_t>(commandBuffers.size());

		//Allocation des buffers de commande par Vulkan
		if(vkAllocateCommandBuffers(ceDevice.device(), &allocInfo, commandBuffers.data()) != VK_SUCCESS)
		{
			throw std::runtime_error("Failed to allocate command buffers");
		}
	}

	void FirstApp::freeCommandBuffers()
	{
		vkFreeCommandBuffers(ceDevice.device(), ceDevice.getCommandPool(), static_cast<uint32_t>(commandBuffers.size()), commandBuffers.data());
		commandBuffers.clear();
	}

	void FirstApp::recreateSwapChain()
	{
		VkExtent2D extent = ceWindow.getExtent();
		//Pause le programme tant et aussi longtemps que la windows a une dimension en train d'etre resized
		while(extent.width == 0 || extent.height == 0)
		{
			extent = ceWindow.getExtent();
			glfwWaitEvents();
		}

		//Attendre que la swapchain ne soit plus utilisee
		vkDeviceWaitIdle(ceDevice.device());
		swapChain = nullptr;
		//Avant de creer une nouvelle swapchain
		swapChain = std::make_unique<CeSwapChain>(ceDevice, extent);

		if(swapChain == nullptr)
		{
			swapChain = std::make_unique<CeSwapChain>(ceDevice, extent);
		}
		else
		{
			swapChain = std::make_unique<CeSwapChain>(ceDevice, extent, std::move(swapChain));
			if(swapChain->imageCount() != commandBuffers.size())
			{
				freeCommandBuffers();
				createCommandBuffers();
			}
		}

		//TODO: Optimisation future
		//Vérifier si la nouvelle render pass est compatible avec le pipeline et, si c'est le cas, ne pas call createPipeline()
		//Le gars a link de la documentation sur ça dans l'épisode 8 mais ngl j'espère qu'il va le faire j'ai vrm la flemme de check ça
		createPipeline();
	}

	void FirstApp::recordCommandBuffer(int imageIndex)
	{
			VkCommandBufferBeginInfo beginInfo{};
			beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

			if(vkBeginCommandBuffer(commandBuffers[imageIndex], &beginInfo) != VK_SUCCESS)
			{
				throw std::runtime_error("Failed to begin recording command buffer");
			}

			VkRenderPassBeginInfo renderPassInfo{};
			renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
			renderPassInfo.renderPass = swapChain->getRenderPass();
			renderPassInfo.framebuffer = swapChain->getFrameBuffer(imageIndex);

			renderPassInfo.renderArea.offset = {0, 0};
			renderPassInfo.renderArea.extent = swapChain->getSwapChainExtent();

			std::array<VkClearValue, 2> clearValues{};
			//Le buffer a l'index 0 est le color attachment, on ne specifie dont pas de depth stencil
			clearValues[0].color = {0.1f, 0.1f, 0.1f, 1.0f};
			//Le buffer a l'index 1 est le depth buffer, on ne specifie donc pas de couleur
			clearValues[1].depthStencil = {1.0f, 0};
			renderPassInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
			renderPassInfo.pClearValues = clearValues.data();

			vkCmdBeginRenderPass(commandBuffers[imageIndex], &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

			VkViewport viewport{};
			viewport.x = 0.0f;
			viewport.y = 0.0f;
			viewport.width = static_cast<float>(swapChain->getSwapChainExtent().width);
			viewport.height = static_cast<float>(swapChain->getSwapChainExtent().height);
			viewport.minDepth = 0.0f;
			viewport.maxDepth = 1.0f;
			VkRect2D scissor{{0, 0}, swapChain->getSwapChainExtent()};
			vkCmdSetViewport(commandBuffers[imageIndex], 0, 1, &viewport);
			vkCmdSetScissor(commandBuffers[imageIndex], 0, 1, &scissor);
			
			cePipeline->bind(commandBuffers[imageIndex]);
			ceModel->bind(commandBuffers[imageIndex]);
			ceModel->draw(commandBuffers[imageIndex]);

			vkCmdEndRenderPass(commandBuffers[imageIndex]);
			if(vkEndCommandBuffer(commandBuffers[imageIndex]) != VK_SUCCESS)
			{
				throw std::runtime_error("Failed to record command buffer");
			}
	}

	void FirstApp::drawFrame()
	{
		uint32_t imageIndex;
		VkResult result = swapChain->acquireNextImage(&imageIndex);

		if(result == VK_ERROR_OUT_OF_DATE_KHR)
		{
			recreateSwapChain();
			return;
		}

		if(result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
		{
			throw std::runtime_error("Failed to acquire the next swapchain image");
		}

		recordCommandBuffer(imageIndex);
		result = swapChain->submitCommandBuffers(&commandBuffers[imageIndex], &imageIndex);

		if(result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR || ceWindow.wasWindowResized())
		{
			ceWindow.resetWindowResizeFlag();
			recreateSwapChain();
			return;
		}

		if(result != VK_SUCCESS)
		{
			throw std::runtime_error("Failed to present the next swapchain image (resized window?)");
		}
	}
}