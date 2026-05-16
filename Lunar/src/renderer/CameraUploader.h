#pragma once
#include <core/core.h>
#include "ResourceManager.hpp"

#include "object/CameraData.hpp"

namespace lunar 
{
	class LUNAR_EXPORT CameraUploader
	{
	public:
		void init(ResourceManager& rm);

		void bind();

		void uploadCameraData(const CameraData& cd);
	private:
		UniformBuffer* ubo_CameraBuffer;
	};
}