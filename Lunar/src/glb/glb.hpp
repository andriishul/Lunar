#pragma once
#include "glb_json.hpp"
#include <fstream>

#include <core/log.h>

namespace lunar::glb 
{
#define GLB_GLTF_FORMAT 0x46546C67


    enum CHUNK_TYPE : uint32_t
    {
        JSON = 0x4E4F534A,
        BIN = 0x004E4942
    };

    struct GLBChuck
    {
        uint32_t length;
        CHUNK_TYPE type;
    };

    struct GLBHeader
    {
        uint32_t magic;
        uint32_t version;
        uint32_t length;
    };

    inline const std::byte* read_glb_header(const std::byte* buffer, GLBHeader& header)
    {
        uint32_t nxt = sizeof(header.magic);
        memcpy(&header.magic, buffer, nxt);
        buffer += nxt;
        memcpy(&header.version, buffer, nxt);
        buffer += nxt;
        memcpy(&header.length, buffer, nxt);
        buffer += nxt;
        return buffer;
    }

    inline const std::byte* read_chunk(const std::byte* ibuffer, GLBChuck& chunk)
    {
        uint32_t nxt = sizeof(uint32_t);
        memcpy(&chunk.length, ibuffer, nxt);
        assert(chunk.length > 0 && "Chunk length looks suprisingly empty.");
        ibuffer += nxt;
        memcpy(&chunk.type, ibuffer, nxt);
        assert((chunk.type == JSON || chunk.type == BIN) && "Unknown chunk type.");
        ibuffer += nxt;
        return ibuffer;
    }

    inline const std::byte* read_string(const std::byte* ibuffer, std::string& str, uint32_t size)
    {
        str.resize(size);
        memcpy(str.data(), ibuffer, size);
        return ibuffer + size;
    }

    inline void read_glb(const std::string& filename, GLBscene& scene)
    {
        std::vector<std::byte> buffer;
        {
            std::ifstream ifs(filename, std::ios::binary | std::ios::ate);
            if (ifs.is_open() && ifs.good())
            {
                uint32_t end = static_cast<uint32_t>(ifs.tellg());
                buffer.resize(end);
                ifs.seekg(0, std::ios::beg);
                ifs.read(reinterpret_cast<char*>(buffer.data()), end);
            }
            else
            {
                LOG(GLB_FILE) << "Failed to open the file: " << filename << LOG_ENDL;
                return;
            }
        }
        GLBHeader header; GLBChuck chunk;
        {
            const std::byte* const_pointer = buffer.data();
            const_pointer = read_glb_header(const_pointer, header);


            if (header.magic != GLB_GLTF_FORMAT)
            {
                LOG(GLB_FILE) << "Invalid file: " << filename << LOG_ENDL;
                return;
            }

            const_pointer = read_chunk(const_pointer, chunk);

            std::string json;

            if (chunk.type == JSON)
            {
                const_pointer = read_string(const_pointer, json, chunk.length);
            }
            else
            {
                LOG(GLB_FILE) << "Wrong chunk detected: NON JSON" << LOG_ENDL;
                return;
            }

            const_pointer = read_chunk(const_pointer, chunk);

            const std::byte* bin_data = const_pointer;
            if (chunk.type == BIN)
            {
                const_pointer += chunk.length;
            }
            else
            {
                LOG(GLB_FILE) << "Wrong chunk detected: NON BIN" << LOG_ENDL;
                return;
            }
            scene = std::move(load_scene(json, bin_data, chunk.length));
        }
    }


}