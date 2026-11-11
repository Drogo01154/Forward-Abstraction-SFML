#pragma once
#include<iostream>
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <Converters.h>

namespace nlohmann
{
	//glm vector serialization
	template <typename T, glm::length_t N, glm::qualifier P>
	struct adl_serializer<glm::vec<N, T, P>>
	{
		inline static void to_json(json& j, const glm::vec<N, T, P>& vec)
		{
			j = json::array();
			for (glm::length_t i = 0; i < N; ++i)
			{
				j.push_back(vec[i]);
			}
		}
		inline static void from_json(const json& j, glm::vec<N, T, P>& vec)
		{
			if (j.size() != N)
			{
				Skateboard::Log::Logger::LogMessage(Skateboard::Log::Critical, "Invalid JSON format for glm::vec, incorrect number of elements!");
			}
			for (glm::length_t i = 0; i < N; ++i)
			{
				vec[i] = j[i].get<T>();
			}
		}
	};


	// glm quaternion serialization
	template <typename T, glm::qualifier P>
	struct adl_serializer<glm::qua<T, P>> {
		inline static void to_json(json& j, const glm::qua<T, P>& qua) {
			// Serialize quaternion as an array
			j = json::object();
			j["w"] = qua.w;
			j["x"] = qua.x;
			j["y"] = qua.y;
			j["z"] = qua.z;
		}
		inline static void from_json(const json& j, glm::qua<T, P>& qua) {
			qua.w = j["w"].get<T>();
			qua.x = j["x"].get<T>();
			qua.y = j["y"].get<T>();
			qua.z = j["z"].get<T>();
		}
	};

	//glm mat serialization
	template <typename T, glm::length_t N0, glm::length_t N1, glm::qualifier P>
	struct adl_serializer<glm::mat<N0, N1, T, P>> {
		inline static void to_json(json& j, const glm::mat<N0, N1, T, P>& mat)
		{
			j = json::array();
			for (glm::length_t i = 0; i < N0; ++i)
			{
				j[i] = json::array();
				for (glm::length_t z = 0; z < N1; ++z)
				{
					j[i].push_back(mat[i][z]);
				}
			}
		}

		inline static void from_json(const json& j, glm::mat<N0, N1, T, P>& mat)
		{
			if (j.size() != N0)
			{
				Skateboard::Log::Logger::LogMessage(Skateboard::Log::Critical, "Invalid JSON format for glm::mat, incorrect number of elements!");
			}
			for (glm::length_t i = 0; i < N0; ++i) {
				json jj = j[i];
				if (jj.size() != N1)
				{
					Skateboard::Log::Logger::LogMessage(Skateboard::Log::Critical, "Invalid JSON format for glm::mat, incorrect number of elements!");
				}
				for (glm::length_t z = 0; z < N1; ++z)
				{
					mat[i][z] = jj[z].get<T>();
				}
			}
		}
	};

	template <>
	struct adl_serializer<std::wstring> {
		inline static void to_json(json& j, const std::wstring& str) {
			j = Converters::convert_from_wstring(str);
		}
		inline static void from_json(const json& j, std::wstring& str) {
			str = Converters::convert_to_wstring(j.get<std::string>());
		}
	};
}