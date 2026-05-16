#pragma once
#include <cstdint>
#include <limits>
#include <array>

namespace lunar::math {

    template<typename T, uint32_t S>
    struct vec
    {
    public:
        explicit vec(T t) 
        {
            for (uint32_t i = 0; i < S; ++i) raw[i] = t;
        }

        vec() : vec(T(0))
        {
        }

        vec(const T* ptr)
        {
            if (!ptr)
            {
                for (uint32_t i = 0; i < S; ++i) raw[i] = T(0);
                return;
            }

            for (uint32_t i = 0; i < S; ++i)
                raw[i] = ptr[i];
        }

		vec(const std::array<T, S>& arr) : raw(arr)
        {
        }

        template<uint32_t otherS>
        vec(const vec<T, otherS>& vec)
        {
            for (uint32_t i = 0; i < S; ++i) raw[i] = vec[i];
        }



        template<typename ... Args>
        explicit vec(T t1, T t2, Args... args)
        {
            static_assert(S == 2 + sizeof...(Args), "Size mismatch");
            raw[0] = t1;
            raw[1] = t2;
            std::array<T, sizeof...(Args)> arr{ static_cast<T>(args)... };
            for (uint32_t i = 0; i < static_cast<uint32_t>(arr.size()); ++i)
                raw[2 + i] = arr[i];
        }



        const T& operator[](uint32_t i) const { return raw[i]; }
        T& operator[](uint32_t i) { return raw[i]; }

        const T* ptr() const { return raw.data(); }
    private:
        std::array<T, S> raw;
    };

    template<typename T, uint32_t S>
    constexpr inline vec<T, S> operator+(const vec<T, S>& v1, const vec<T, S>& v2) {
        vec<T, S> v{};
        for (uint32_t i = 0; i < S; ++i) v[i] = v1[i] + v2[i];
        return v;
    }

    template<typename T, uint32_t S>
    constexpr inline vec<T, S> operator-(const vec<T, S>& v1, const vec<T, S>& v2) {
        vec<T, S> v{};
        for (uint32_t i = 0; i < S; ++i) v[i] = v1[i] - v2[i];
        return v;
    }

    template<typename T, uint32_t S>
    constexpr inline vec<T, S> operator-(const vec<T, S>& v) {
        return vec<T, S>(T(0)) - v;
    }

    template<typename T, uint32_t S>
    constexpr inline vec<T, S> operator*(const vec<T, S>& v1, const vec<T, S>& v2) {
        vec<T, S> v{};
        for (uint32_t i = 0; i < S; ++i) v[i] = v1[i] * v2[i];
        return v;
    }

    template<typename T, uint32_t S>
    constexpr inline vec<T, S> operator*(const vec<T, S>& v1, T s) {
        vec<T, S> v{};
        for (uint32_t i = 0; i < S; ++i) v[i] = v1[i] * s;
        return v;
    }

    template<typename T, uint32_t S>
    constexpr inline vec<T, S> operator/(const vec<T, S>& v1, T s) {
        vec<T, S> v{};
        for (uint32_t i = 0; i < S; ++i) v[i] = v1[i] / s;
        return v;
    }

    template<typename T>
    constexpr inline vec<T, 3> cross(const vec<T, 3>& v1, const vec<T, 3>& v2) {
        return vec<T, 3>(
            v1[1] * v2[2] - v1[2] * v2[1],
            v1[2] * v2[0] - v1[0] * v2[2],
            v1[0] * v2[1] - v1[1] * v2[0]
        );
    }

    template<typename T, uint32_t S>
    constexpr inline T dot(const vec<T, S>& v1, const vec<T, S>& v2) {
        T result = v1[0] * v2[0];
        for (uint32_t i = 1; i < S; ++i) result += v1[i] * v2[i];
        return result;
    }

    template<typename T, uint32_t S>
    constexpr inline T length(const vec<T, S>& v) {
        return std::sqrt(dot(v, v));
    }

    template<typename T, uint32_t S>
    constexpr inline vec<T, S> normalize(const vec<T, S>& v) {
        T len = length(v);
        return (len > std::numeric_limits<T>::epsilon()) ? (v / len) : vec<T, S>{};
    }

    template<typename T, uint32_t S>
    std::ostream& operator<<(std::ostream& os, const vec<T, S>& v) 
    {
        os << "[ ";
        for (uint32_t i = 0; i < S; ++i) os << v[i] << " ";
        return os << "]";
    }
}