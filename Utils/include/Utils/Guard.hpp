#pragma once

#include "Format.hpp"

#include <stdexcept>

namespace Utils {

	/**
	 @brief Checks if parameters are equal
	 @param a Type 1
	 @param b Type 2
	 @param message Custom error message
	 @throws std::invalid_argument if the values do not match
	*/
	template<typename T, typename U>
	void Verify(const T& a, const U& b, const char* message = "[UNKNOWN] : Values from 2 types didn't match. No error message given.")
	{
		if (a != b)
		{
			throw std::invalid_argument(message);
		}
	}

	/**
	 @brief Checks if parameters are NOT equal
	 @param a Type 1
	 @param b Type 2
	 @param message Custom error message
	 @throws std::invalid_argument if the values do match
	*/
	template<typename T, typename U>
	void VerifyNot(const T& a, const U& b, const char* message = "[UNKNOWN] : Values from 2 types did match. No error message given.")
	{
		if (a == b)
		{
			throw std::invalid_argument(message);
		}
	}

	template<typename T>
	void VerifyVk(const T& a, const char* message = "[VULKAN] : Return param was not VK_SUCCESS.")
	{
		if (a != VK_SUCCESS)
		{
			
			throw std::invalid_argument(message);
			Utils::Warn(a + "");
		}
	}

}
