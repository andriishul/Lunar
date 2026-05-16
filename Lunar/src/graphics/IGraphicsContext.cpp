#include "IGraphicsContext.hpp"
#include "gl/glGraphicsContext.hpp"

namespace lunar {

	IGraphicsContext* IGraphicsContext::createGL()
	{
		return new opengl::glGraphicsContext;
	}
}