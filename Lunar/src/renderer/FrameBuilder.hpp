#pragma once
#include "Entity.hpp"
#include "object/MeshInstance.hpp"
#include "object/MeshRange.hpp"
#include "object/Material.hpp"

#include "animation/AnimationEvaluator.hpp"
namespace lunar
{
	class FrameBuilder
	{
	public:
		inline void clear()
		{
			m_BoneBuffer.clear();
			m_Instances.clear();
			m_MaterialBuffer.clear();
		}


        inline void process(const Entity& e)
        {
            if (e.empty()) return;
            const Model& m = *(e.get_model());

            math::mat4 worldRoot = e.transform.getTransformationMat();

            std::vector<int32_t> boneOffsets(m.skeletons.size(), -1);

            if (e.animation.playing && e.animation.current) 
            {
                Pose pose; 

                for (size_t i = 0; i < m.skeletons.size(); ++i)
                {
                    const Skeleton& skel = m.skeletons[i];

                    animator.evaluate(skel, *e.animation.current,
                        e.animation.time, pose);

                    boneOffsets[i] = (int32_t)m_BoneBuffer.size();
                    m_BoneBuffer.insert(m_BoneBuffer.end(), pose.begin(), pose.end());
                }
            }

            for (const MeshRange& mesh : m.meshes) 
            {
                MeshInstance inst;

                if (mesh.skinned && e.animation.playing) 
                {
                    inst.modelMatrix = worldRoot;
                    inst.boneOffset = boneOffsets[mesh.skinIndex];
                }
                else 
                {
                    const Node& node = m.nodes[mesh.nodeIndex];
                    math::mat4 nodeLocal = math::translate(node.translation) *
                        math::quat_to_mat(node.rotation) *
                        math::scale(node.scale);

                    inst.modelMatrix = worldRoot * nodeLocal;
                    inst.boneOffset = -1;
                }

                inst.materialIndex = mesh.materialId + (int32_t)m_MaterialBuffer.size();
                m_Instances.push_back(inst);
            }

            m_MaterialBuffer.insert(m_MaterialBuffer.end(), m.materials.begin(), m.materials.end());
        }
		const auto& instances() const { return m_Instances; }
		const auto& material_buffer() const { return m_MaterialBuffer; }
		const auto& bone_buffer() const { return m_BoneBuffer; }
	private:
        AnimationEvaluator animator;
		std::vector<Material> m_MaterialBuffer;
		std::vector<math::mat4> m_BoneBuffer;
		std::vector<MeshInstance> m_Instances;
	};
}