#pragma once
#include "AnimationClip.hpp"
#include "Skeleton.hpp"
#include <math/mix.h>
#include <math/transform.h>
#include <core/log.h>

namespace lunar
{
    using Pose = std::vector<math::mat4>;

    class AnimationEvaluator
    {
    public:
        void evaluate(const Skeleton& skeleton, const AnimationClip& clip, float_t time, Pose& final)
        {
            final.assign(skeleton.joints.size(), Pose::value_type::identity());
            Pose local(skeleton.bindPoses.size(), Pose::value_type::identity());
            Pose global(skeleton.bindPoses.size(), Pose::value_type::identity());

            for (auto i = 0; i < skeleton.bindPoses.size(); ++i)
            {
                const auto& bp = skeleton.bindPoses[i];
                local[i] = math::translate(bp.translation)
                    * math::quat_to_mat(bp.rotation)
                    * math::scale(bp.scale);
            }


            for (auto& channel : clip.channels)
            {
                auto nodeIndex = channel.nodeIndex;

                const auto& bindPose = skeleton.bindPoses[nodeIndex];

                auto t = sample(channel.translation, time, bindPose.translation);
                auto r = sample(channel.rotation, time, bindPose.rotation);
                auto s = sample(channel.scale, time, bindPose.scale);

                local[nodeIndex] = math::translate(t)
                    * math::quat_to_mat(r) * math::scale(s);
            }

            for (auto idx : skeleton.evalOrder)
            {
                auto parentIndex = skeleton.parents[idx];

                if (parentIndex == -1) global[idx] = local[idx];
                else global[idx] = global[parentIndex] * local[idx];
            }

            for (uint32_t i = 0; i < skeleton.joints.size(); ++i)
            {
                uint32_t nodeIdx = skeleton.joints[i];

                final[i] = global[nodeIdx] * skeleton.inverseBindMat[i];
            }
        }

    private:
        float_t m_time = 0.f;

        template<typename T>
        std::pair<const Keyframe<T>&, const Keyframe<T>&>
            find_keyframes(const std::vector<Keyframe<T>>& keys, float_t time) const
        {
            auto it = std::lower_bound(
                keys.begin(), keys.end(), time,
                [](const Keyframe<T>& kf, float_t ts) { return kf.time < ts; });

            if (it == keys.begin())
                return { *it, *it };

            if (it == keys.end())
            {
                const auto& last = keys.back();
                return { last, last };
            }

            const auto& next = *it;
            const auto& prev = *(it - 1);
            return { prev, next };
        }

        math::vec3 sample(const std::vector<Keyframe<math::vec3>>& keys,
            float_t time, const math::vec3& defVal) const
        {
            if (keys.empty()) return defVal;

            auto [kf1, kf2] = find_keyframes(keys, time);

            if (kf1.time == kf2.time)
                return kf1.value;

            float_t t = (time - kf1.time) / (kf2.time - kf1.time);
            return math::mix::lerp(kf1.value, kf2.value, t);
        }

        math::quat sample(const std::vector<Keyframe<math::quat>>& keys,
            float_t time, math::quat q) const
        {
            if (keys.empty()) return q;

            auto [kf1, kf2] = find_keyframes(keys, time);

            if (kf1.time == kf2.time)
                return kf1.value;

            float_t t = (time - kf1.time) / (kf2.time - kf1.time);
            return math::mix::slerp(kf1.value, kf2.value, t);
        }
    };
}
