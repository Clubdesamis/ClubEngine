#pragma once

#include "ce_window.hpp"
#include "ce_pipeline.hpp"
#include "ce_device.hpp"
#include "ce_swap_chain.hpp"
#include "ce_model.hpp"

//std

#include <memory>
#include <vector>
#include <math.h>

namespace ce
{
class FirstApp
{
	public:
	static const uint32_t WIDTH = 1200;
	static const uint32_t HEIGHT = 900;

	FirstApp();
	~FirstApp();

	FirstApp(const FirstApp &) = delete;
	FirstApp &operator=(const FirstApp &) = delete;

	void run();

	private:
	void makeSierpinskiTriangle(CeModel::Vertex a, CeModel::Vertex b, CeModel::Vertex c, uint32_t depth, std::vector<CeModel::Vertex>& vertices);
	void loadModels();
	void createPipelineLayout();
	void createPipeline();
	void createCommandBuffers();
	void freeCommandBuffers();
	void drawFrame();
	void recreateSwapChain();
	void recordCommandBuffer(int imageIndex);

	CeWindow ceWindow{WIDTH, HEIGHT, "ClubEngine"};
	CeDevice ceDevice{ceWindow};
	std::unique_ptr<CeSwapChain> swapChain;
	//CePipeline cePipeline{ceDevice, "shaders/simple_shader.vert.spv", "shaders/simple_shader.frag.spv", CePipeline::defaultPipelineConfig(WIDTH, HEIGHT)};
	std::unique_ptr<CePipeline> cePipeline;
	VkPipelineLayout pipelineLayout;
	std::vector<VkCommandBuffer> commandBuffers;

	std::unique_ptr<CeModel> ceModel;
};
}