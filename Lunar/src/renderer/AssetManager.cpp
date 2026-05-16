#include "AssetManager.hpp"
#include <glb/glb.hpp>
namespace lunar
{
	struct AssetManager::Impl
	{
		std::unordered_map<std::string, Model> models;
	};

	using namespace glb;

	static bool emptySkinning(const math::ivec4& joint, const math::vec4 weight) 
	{
		return (weight[0] + weight[1] + weight[2] + weight[3] <= 0.0f) || (joint[0] < 0);
	}

	struct GLBBuilder
	{
	public:
		ResourceManager& rm;
		const GLBscene& sceneGLB;

		inline Model build_model()
		{
			Model model;

			for (const auto& nodeGLB : sceneGLB.nodes)
			{
				Node n;
				n.translation = nodeGLB.translation;
				n.rotation = nodeGLB.rotation;
				n.scale = nodeGLB.scale;
				n.parent = nodeGLB.parent;
				model.nodes.push_back(n);
			}


			using namespace glb::model_loader;

			std::vector<GLBvertex> allVertices;
			std::vector<uint32_t> allIndices;

			uint32_t vertexOffset = 0;
			uint32_t indexOffset = 0;

			for (uint32_t i = 0; i < (uint32_t)sceneGLB.nodes.size(); ++i)
			{
				const auto& nodeGLB = sceneGLB.nodes[i];

				if (nodeGLB.meshIndex == GLB_NOT_FOUND) continue;
				const auto& meshGLB = sceneGLB.meshes[nodeGLB.meshIndex];

				for (const auto& primGLB : meshGLB.primitives)
				{
					MeshRange range;
					range.skinIndex = (int32_t)nodeGLB.skinIndex;
					range.skinned = (range.skinIndex >= 0);
					range.nodeIndex = i;
					range.vertexOffset = vertexOffset;
					range.indexOffset = indexOffset;
					range.vertexCount = (uint32_t)primGLB.vertices.size();
					range.indexCount = (uint32_t)primGLB.indices.size();
					range.materialId = primGLB.materialId;


					bool beginEmptySkinned = emptySkinning(primGLB.vertices[0].JOINTS, primGLB.vertices[0].WEIGHTS);
					bool endEmptySkinned = emptySkinning(primGLB.vertices.back().JOINTS, primGLB.vertices.back().WEIGHTS);

					range.skinned = (nodeGLB.skinIndex != GLB_NOT_FOUND && 
						(!beginEmptySkinned && !endEmptySkinned));

					allVertices.insert(allVertices.end(), primGLB.vertices.begin(), primGLB.vertices.end());
					allIndices.insert(allIndices.end(), primGLB.indices.begin(), primGLB.indices.end());

					vertexOffset += range.vertexCount;
					indexOffset += range.indexCount;

					model.meshes.push_back(range);
				}

			}


			for (const auto& skinGLB : sceneGLB.skins)
			{
				Skeleton skel;
			
				for (const auto& nodeGLB : sceneGLB.nodes)
				{
					BindPose bindPose
					{
						.translation = nodeGLB.translation,
						.rotation = nodeGLB.rotation,
						.scale = nodeGLB.scale
					};
					skel.bindPoses.push_back(bindPose);
					skel.parents.push_back(nodeGLB.parent);
				}

				skel.joints = skinGLB.joints;
				skel.inverseBindMat = skinGLB.inversBindMatrices;
				build_skeleton_eval_order(skel);
				model.skeletons.push_back(skel);
			}

			MemoryLayout layout = {
				{
					{ DATA_TYPE::FLOAT, 3, false, offsetof(GLBvertex, POSITION) },
					{ DATA_TYPE::FLOAT, 3, false, offsetof(GLBvertex, NORMAL) },
					{ DATA_TYPE::FLOAT, 2, false, offsetof(GLBvertex, TEXCOORD) },
					{ DATA_TYPE::FLOAT, 4, false, offsetof(GLBvertex, TANGENT) },
					{ DATA_TYPE::INT,   4, false, offsetof(GLBvertex, JOINTS) },
					{ DATA_TYPE::FLOAT, 4, false, offsetof(GLBvertex, WEIGHTS) }
				}
			};

			auto hVBO = rm.create_vertex_buffer_handle(
				(std::byte*)allVertices.data(),
				static_cast<uint32_t>(allVertices.size() * sizeof(GLBvertex))
			);

			if (!allIndices.empty())
			{
				auto hIBO = rm.create_index_buffer_handle(
					allIndices.data(),
					static_cast<uint32_t>(allIndices.size() * sizeof(uint32_t))
				);
				model.hVAO = rm.create_vertex_array_handle(layout, hVBO, hIBO);
			}
			else
			{
				model.hVAO = rm.create_vertex_array_handle(layout, hVBO);
			}
			read_animation_clips(model.clips);
			insert_materials(model);
			return model;
		}

		void build_skeleton_eval_order(Skeleton& skeleton) 
		{
			std::vector<std::vector<int32_t>> children(sceneGLB.nodes.size());
			std::vector<uint32_t> rootNodes;

			for (uint32_t i = 0; i < sceneGLB.nodes.size(); ++i) 
			{
				if (sceneGLB.nodes[i].parent == -1) 
				{
					rootNodes.push_back(i);
				}
				else {
					children[sceneGLB.nodes[i].parent].push_back(i);
				}
			}

			skeleton.evalOrder.clear();
			for (uint32_t root : rootNodes) 
				dfs(root, children, skeleton.evalOrder);

		}

		// Prepares frames for each channel
		inline void read_animation_clips(std::vector<AnimationClip>& clips)
		{
			for (auto& clipGLB : sceneGLB.animations)
			{
				AnimationClip clip;
				clip.name = clipGLB.name;
				clip.duration = clipGLB.duration;
				LOG(ANIMATION_CLIP_INITIALIZED) << clip.name << LOG_ENDL;

				std::unordered_map<int32_t, uint32_t> channelMap;
				{

					for (auto& track : clipGLB.translationTracks)
					{
						auto& channel = get_channel(clip, channelMap, track.nodeIndex);

						for (auto& frame : track.frames)
						{
							channel.translation.push_back({ .time = frame.time, .value = frame.value /*frame.inTangent, frame.outTangent*/ });
						}

					}
					for (auto& track : clipGLB.rotationTracks)
					{
						auto& channel = get_channel(clip, channelMap, track.nodeIndex);

						for (auto& frame : track.frames)
						{
							channel.rotation.push_back({ .time = frame.time, .value = frame.value /*frame.inTangent, frame.outTangent*/ });
						}
					}
					for (auto& track : clipGLB.scaleTracks)
					{
						auto& channel = get_channel(clip, channelMap, track.nodeIndex);

						for (auto& frame : track.frames)
						{
							channel.scale.push_back({ .time = frame.time, .value = frame.value /*frame.inTangent, frame.outTangent*/ });
						}
					}


				}

				clips.push_back(std::move(clip));
			}

		}
	private:
		void dfs(int32_t parent,
			const std::vector<std::vector<int32_t>>& children,
			std::vector<uint32_t>& order)
		{
			order.push_back(parent);

			for (int32_t child : children[parent])
				dfs(child, children, order);
		}


		//	@returns a reference to the channel for the given joint, creating it if it doesn't exist.
		AnimationClip::Channel& get_channel(AnimationClip& clip,
			std::unordered_map<int32_t, uint32_t>& channelMap,
			int32_t nodeIndex)
		{
			if (channelMap.contains(nodeIndex))
				return clip.channels[channelMap[nodeIndex]];

			uint32_t id = (uint32_t)clip.channels.size();
			clip.channels.push_back({});
			clip.channels.back().nodeIndex = nodeIndex;
			channelMap[nodeIndex] = id;
			return clip.channels.back();
		}
		void set_texture(uint32_t texture_id, uint64_t& hTexture)
		{
			if (texture_id != GLB_NOT_FOUND)
			{
				material_loader::GLBtexture texture = sceneGLB.textures[texture_id];

				material_loader::GLBimage* image = texture.image;
				if (image)
				{
					hTexture = rm.create_texture_handle(to_source(*image));
				}
			}
		}

		TextureSource to_source(const material_loader::GLBimage& image)
		{
			return
			{
				.pixels = image.pixels.data(),
				.width = image.width,
				.height = image.height,
				.type = (TEXTURE_TYPE)image.format
			};
		}

		void insert_materials(Model& model)
		{
			for (const auto& glbMat : sceneGLB.materials)
			{
				Material m;

				m.baseColorFactor = glbMat.baseColorFactor;
				m.emissiveFactor = glbMat.emissiveFactor;
				m.metallicFactor = glbMat.metallicFactor;
				m.normalScale = glbMat.normalScale;
				m.occlusionStrength = glbMat.occlusionStrength;
				m.roughnessFactor = glbMat.roughnessFactor;
				m.alphaCutoff = glbMat.alphaCutoff;
				m.alphaMode = static_cast<int32_t>(glbMat.alphaMode);
				m.doubleSided = static_cast<int32_t>(glbMat.doubleSided);

					set_texture(glbMat.baseColorTexture, m.baseColor);

					set_texture(glbMat.emissiveTexture, m.emissive);

					set_texture(glbMat.metallicRoughnessTexture, m.metallicRoughness);

					set_texture(glbMat.normalTexture, m.normal);

				model.materials.push_back(m);
			}
		}
	};





	AssetManager::AssetManager(ResourceManager& rm) : m_rm(rm), m_impl(new Impl)
	{
	}

	AssetManager::~AssetManager() = default;

	void AssetManager::Init()
	{
		LOG(TODO) << "Implement cubicspline asset parsing and skeletal animation, check types for vertices and indices. GLTF/GLB supports many, \nAssetManager.cpp, line 206, GLBModelBuilder, glb::GLBtrack glb_json/glb_structs.hpp" << LOG_ENDL;
	}

	void AssetManager::LoadGLB(const std::string& name, const std::string& path)
	{
		if (!std::filesystem::exists(path))
		{
			LOG(GLB_MODEL_NOT_FOUND) << std::quoted(path) << " file doesnot exist." << LOG_ENDL;
			return;
		}
		else 
		{
			LOG(GLB_MODEL_LOADING) << "name: " << std::quoted(name) << " processing..." << LOG_ENDL;
		}
		GLBscene sceneGLB;
		read_glb(path, sceneGLB);

		GLBBuilder builder
		{
			.rm = m_rm,
			.sceneGLB = sceneGLB
		};

		if (!m_impl->models.contains(name))
		{
			Model model = builder.build_model();

			m_impl->models.emplace(name, model);
		}
		else LOG(GLB_MODEL_FOUND) << "Model: " << std::quoted(name) << " already added." << LOG_ENDL;
	}
	const Model* AssetManager::GetModel(const std::string& name) const
	{
		if (m_impl->models.contains(name))
		{
			return &m_impl->models[name];
		}
		else
		{
			LOG(MODEL_NOT_FOUND) << "There is no model called: " << std::quoted(name) << " exists!" << LOG_ENDL;
			return nullptr;
		}
	}
	bool AssetManager::UnloadModel(const std::string& name)
	{
		auto it = m_impl->models.find(name);
		if (it != m_impl->models.cend())
		{
			bool result = true;
			for (auto& mat : (it->second).materials)
			{
				result &= m_rm.destroy_texture_handle(mat.baseColor);
				result &= m_rm.destroy_texture_handle(mat.emissive);
				result &= m_rm.destroy_texture_handle(mat.metallicRoughness);
				result &= m_rm.destroy_texture_handle(mat.normal);
				result &= m_rm.destroy_texture_handle(mat.occlusion);
			}
			m_rm.destroy_vertex_array_handle(it->second.hVAO);
			return result;
		}

		return false;
	}
	const AnimationClip* lunar::AssetManager::GetAnimation(const Model& model, const std::string& animName) const
	{
		auto beg = model.clips.cbegin();

		auto end = model.clips.cend();

		auto it = std::find_if(beg, end, [animName](const AnimationClip& clip) {return clip.name == animName;});
		
		if (it == end) 
		{
			LOG(ANIMATION_CLIP_NOT_FOUND) << std::quoted(animName) << LOG_ENDL;
			return nullptr;
		}

		return &(*it);
	}
	const Skeleton* AssetManager::GetSkeleton(const Model& model, uint32_t index) const
	{
		if (index >= model.skeletons.size()) 
		{
			LOG(SKELETON_NOT_FOUND) << "Skeleton at index: " << index << LOG_ENDL;
			return nullptr;
		}

		return &model.skeletons[index];
	}
}