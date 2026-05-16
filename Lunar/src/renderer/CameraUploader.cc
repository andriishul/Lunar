#include "CameraUploader.h"

namespace lunar 
{
	void CameraUploader::init(ResourceManager& rm)
	{
		if (!rm.create_uniform_buffer("CameraBuffer", sizeof(CameraData))) 
		{
			return;
		}

		ubo_CameraBuffer = rm.get_uniform_buffer("CameraBuffer");
	}
	void CameraUploader::bind()
	{
		if (ubo_CameraBuffer)
			ubo_CameraBuffer->bind(0);
	}
	void CameraUploader::uploadCameraData(const CameraData& cd)
	{
		if (ubo_CameraBuffer) 
		{
			ubo_CameraBuffer->setData(&cd, sizeof(cd));
		}
	}
}