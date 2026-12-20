/**
 * @file Trial.hpp
 * @brief Declaration of the Trial class
 * @details The Trial class takes a trial name, a model, a controller, kinematics data and ground reaction forces
 *          It runs the simulation for this trial and stores the results in a folder with the same name as the trial
 *          The simulation consists of
 *          1) An analysis with IMUDataReporter to generate the IMU data
 *          2) The Residual Reduction Algorithm to adjust the model and kinematics
 *          3) The Computed Muscle Control tool with the controller to evaluate the work done by muscles
 *          4) An analysis with ProbeReporter to generate metabolic data
 *
 * @author Samuel Savaria
 * @date 2026-11-29
*/
#ifndef BIOGENIUS_SIMULATION_TRIAL_HPP
#define BIOGENIUS_SIMULATION_TRIAL_HPP

#include <OpenSim/OpenSim.h>
#include <filesystem>

/**
 * @brief Declaration of the Trial class
 * @details The Trial class takes a trial name, a model, a controller, kinematics data and ground reaction forces
 *        It runs the simulation for this trial and stores the results in a folder with the same name as the trial
 *        The simulation consists of
 *        1) An analysis with IMUDataReporter to generate the IMU data
 *        2) The Residual Reduction Algorithm to adjust the model and kinematics
 *        3) The Computed Muscle Control tool with the controller to evaluate the work done by muscles
 *        4) An analysis with ProbeReporter to generate metabolic data
 */
class Trial
{
public:
	/**
	 * @brief Constructor that takes a trial name and data for the simulation
	 * @param name        The name of the trial
	 * @param model_file  The path to the model file
	 * @param motion_file The path to the kinematics data
	 * @param grf_file    The path to the ground reaction forces
	 * @param controller  The controller to use during the trial
	 */
	Trial(const std::string& name, const std::filesystem::path& model_file, const std::filesystem::path& motion_file, const std::filesystem::path& grf_file, std::unique_ptr<OpenSim::Controller> controller);

	/*
	 * @brief Run the trial
	 */
	void run();

private:
	/*
	 * @brief Run the Residual Reduction Algorithm to adjust the model and kinematics
	 */
	void runRRA();

	/*
	 * @brief Run an analysis with IMUDataReporter to generate IMU data
	 */
	void runIMUDataReporter();

	/*
	 * @brief Run the Computed Muscle Control tool with the controller
	 */
	void runCMC();

	/*
	 * @brief Run an analysis with ProbeReporter to generate metabolic data
	 */
	void runProbeReporter();

	/*
	 * @brief Convenience function to convert a path to a string. It is used when trying to convert a temporary path object
	 * @param path A path object
	 * @return The path as a string
	 */
	static std::string to_string(const std::filesystem::path& path);

	std::string m_name; //< The name of the trial
	std::filesystem::path m_model_file; //< The path to the model file
	std::filesystem::path m_motion_file; //< The path to the kinematics data file
	std::filesystem::path m_grf_file; //< The path to the ground reaction forces file
	std::unique_ptr<OpenSim::Controller> m_controller; //< The path to the base model file
};

#endif BIOGENIUS_SIMULATION_TRIAL_HPP