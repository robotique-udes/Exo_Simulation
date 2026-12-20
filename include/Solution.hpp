/**
 * @file Solution.hpp
 * @brief Declaration of the Solution abstract class
 * @details The Solution takes the orientations, linear accelerations and angular velocity files and copies their content.
 *          The Solution declares a pure virtual function that gets called by the controller at every time step.
 *			This function takes the current simulation time and must return the desired torque for each motor.
 *          Inside the function, the orientation, linear acceleration and angular velocity for the current time step
 *          can be acquired with the get* helpers.
 *          Concrete classes must implement this function.
 *
 * @author Samuel Savaria
 * @date 2026-12-13
*/
#ifndef BIOGENIUS_SOLUTION_HPP
#define BIOGENIUS_SOLUTION_HPP

#include <OpenSim/OpenSim.h>
#include <string>
#include <array>
#include <map>

/**
 * @brief The Solution takes the orientations, linear accelerations and angular velocity files and copies their content.
 *        The Solution declares a pure virtual function that gets called by the controller at every time step.
 *		  This function takes the current simulation time and must return the desired torque for each motor.
 *        Inside the function, the orientation, linear acceleration and angular velocity for the current time step
 *        can be acquired with the get* helpers.
 *        Concrete classes must implement this function.
 */
class Solution
{
public:
	/**
	 * @brief Pure virtual function that gets called at every by the controller at every time step.
	 * @param time The current time step in seconds
	 * @return The desired torque for each motor
	 */
	virtual std::array<float, 4> getTorque(double time) = 0;

	/**
	 * @brief Read and copy the orientations
	 * @param filename The path to the orientations file
	 */
	void setOrientations(const std::string& filename);

	/**
	 * @brief Read and copy the linear accelerations
	 * @param filename The path to the linear accelerations file
	 */
	void setLinearAccelerations(const std::string& filename);

	/**
	 * @brief Read and copy the angular velocity
	 * @param filename The path to the angular velocity file
	 */
	void setAngularVelocity(const std::string& filename);

protected:
	/**
	 * @brief Get the list of IMU names. The order of the names corresponds to the order of the values returned by the other functions
	 * @return The list of IMU names
	 */
	const std::vector<std::string>& getNames();

	/**
	 * @brief Get the orientations read by the IMUs at that time step
	 * @param time The time step, in seconds
	 * @return The list of orientations read by the IMUs at that time step
	 */
	const std::vector<SimTK::Quaternion>& getOrientation(double time);

	/**
	 * @brief Get the linear accelerations read by the IMUs at that time step
	 * @param time The time step, in seconds
	 * @return The list of linear accelerations read by the IMUs at that time step
	 */
	const std::vector<SimTK::Vec3>& getLinearAcceleration(double time);

	/**
	 * @brief Get the angular velocity read by the IMUs at that time step
	 * @param time The time step, in seconds
	 * @return The list of angular velocity read by the IMUs at that time step
	 */
	const std::vector<SimTK::Vec3>& getAngularVelocity(double time);

private:
	std::vector<std::string> m_imuNames; //< The list of IMU names, in the same order as the other vectors
	std::map<double, std::vector<SimTK::Quaternion>> m_orientations; //< The orientations read by the IMUs at each time step
	std::map<double, std::vector<SimTK::Vec3>> m_linearAccelerations; //< The linear accelerations read by the IMUs at each time step
	std::map<double, std::vector<SimTK::Vec3>> m_angularVelocity; //< The angular velocity read by the IMUs at each time step
};

#endif