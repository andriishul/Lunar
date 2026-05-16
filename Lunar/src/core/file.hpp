#pragma once
#include <string>
#include <fstream>

namespace lunar::reader {

	class TextReader
	{
	public:
		inline const std::string operator()(const std::string& file) const
		{
			std::ifstream ifs(file);

			if (!ifs.is_open())
			{
				return std::string();
			}

			ifs.seekg(0, std::ios::end);

			std::streamoff size = ifs.tellg();
			std::string s(size, 0);

			ifs.seekg(0, std::ios::beg);
			ifs.read(&s[0], size);
			return s;
		}
	};
}