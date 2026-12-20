/**
 * @file Trial.cpp
 * @brief Declaration of the Trial class
 *
 * @author Samuel Savaria
 * @date 2026-11-29
*/
#include "Trial.hpp"

std::string Trial::to_string(const std::filesystem::path& path)
{
	return path.string();
}

Trial::Trial(const std::string& p_name, const std::filesystem::path& p_model_file, const std::filesystem::path& p_motion_file, const std::filesystem::path& p_grf_file, std::unique_ptr<OpenSim::Controller> p_controller)
{
	m_name = p_name;
	m_model_file = p_model_file;
	m_motion_file = p_motion_file;
	m_grf_file = p_grf_file;
	m_controller = std::move(p_controller);
}

void Trial::run()
{
	// Reset the trial's folder
	std::filesystem::remove_all("Results/" + m_name);
	std::filesystem::create_directory("Results/" + m_name);

	// Run the tools
	runRRA();
	runIMUDataReporter();
	runCMC();
	runProbeReporter();
}

void Trial::runRRA()
{
	// Open the motion file to get the time range
	OpenSim::Storage motion = OpenSim::Storage(m_motion_file.string());

	// Configure RRA
	std::filesystem::path opensim_dir = "../../"; // The modified config will be saved in the trial directory so "../../" is needed to get back to the OpenSim directory
	std::unique_ptr<OpenSim::RRATool> RRA = std::make_unique<OpenSim::RRATool>("Config/gait2354_RRA_configuration.xml", false);
	RRA->setForceSetFiles({ to_string(opensim_dir / "Config" / RRA->getForceSetFiles()[0]) });
	RRA->setTaskSetFileName(to_string(opensim_dir / "Config" / RRA->getTaskSetFileName()));
	RRA->setModelFilename(to_string(opensim_dir / m_model_file));
	RRA->setOutputModelFileName(to_string(opensim_dir / "Results" / m_name / "adjusted_" += m_model_file.filename()));
	RRA->setDesiredKinematicsFileName(to_string(opensim_dir / m_motion_file));
	RRA->setExternalLoadsFileName(to_string(opensim_dir / m_grf_file));
	RRA->setResultsDir(to_string(opensim_dir / "Results" / m_name));
	RRA->setInitialTime(motion.getFirstTime());
	RRA->setFinalTime(motion.getLastTime());
	RRA->setName(m_name);

	// Reload the configuration, loading the model this time
	std::string config_file = "Results/" + m_name + "/" + m_name + "_RRA_configuration.xml";
	RRA->print(config_file);
	RRA = std::make_unique<OpenSim::RRATool>(config_file, true);
	RRA->run();
}

void Trial::runIMUDataReporter()
{
	// Open the motion file to get the time range
	OpenSim::Storage motion = OpenSim::Storage("Results/" + m_name + "/" + m_name + "_Kinematics_q.sto");

	// Configure the Analyze Tool and add the IMUDataReporter analysis
	std::filesystem::path opensim_dir = "../../"; // The modified config will be saved in the trial directory so "../../" is needed to get back to the OpenSim directory
	std::unique_ptr<OpenSim::AnalyzeTool> imu_data_reporter = std::make_unique<OpenSim::AnalyzeTool>();
	imu_data_reporter->setModelFilename("adjusted_" + m_model_file.filename().string());
	imu_data_reporter->setCoordinatesFileName(m_name + "_Kinematics_q.sto");
	imu_data_reporter->setInitialTime(motion.getFirstTime());
	imu_data_reporter->setFinalTime(motion.getLastTime());
	imu_data_reporter->setResultsDir(to_string(opensim_dir / "Results" / m_name));
	imu_data_reporter->setName(m_name);
	imu_data_reporter->updAnalysisSet().cloneAndAppend(OpenSim::IMUDataReporter());

	// Reload then run the tool
	std::string config_file = "Results/" + m_name + "/" + m_name + "_IMUDataReporter_configuration.xml";
	imu_data_reporter->print(config_file);
	imu_data_reporter = std::make_unique<OpenSim::AnalyzeTool>(config_file);
	imu_data_reporter->run();
}

void Trial::runCMC()
{
	// Open the motion file to get the time range
	OpenSim::Storage motion = OpenSim::Storage("Results/" + m_name + "/" + m_name + "_Kinematics_q.sto");

	// Configure CMC
	std::filesystem::path opensim_dir = "../../"; // The modified config will be saved in the trial directory so "../../" is needed to get back to the OpenSim directory
	std::unique_ptr<OpenSim::CMCTool> CMC = std::make_unique<OpenSim::CMCTool>("Config/gait2354_CMC_Configuration.xml", false);
	CMC->setForceSetFiles({ to_string(opensim_dir / "Config" / CMC->getForceSetFiles()[0]) });
	CMC->setTaskSetFileName(to_string(opensim_dir / "Config" / CMC->getTaskSetFileName()));
	CMC->setModelFilename("adjusted_" + m_model_file.filename().string());
	CMC->setDesiredKinematicsFileName(m_name + "_Kinematics_q.sto");
	CMC->setExternalLoadsFileName(to_string(opensim_dir / m_grf_file));
	CMC->setExcludedActuators(OpenSim::Array<std::string>({"exo_hip_motor_r", "exo_hip_motor_l", "exo_knee_motor_r", "exo_knee_motor_l"}));
	CMC->setResultsDir(to_string(opensim_dir / "Results" / m_name));
	CMC->setInitialTime(motion.getFirstTime());
	CMC->setFinalTime(motion.getLastTime());
	CMC->setName(m_name);

	// Reload the configuration, loading the tool this time
	std::string config_file = "Results/" + m_name + "/" + m_name + "_CMC_configuration.xml";
	CMC->print(config_file);
	CMC = std::make_unique<OpenSim::CMCTool>(config_file, true);

	// Attach the controller to the model
	if (m_controller != nullptr)
	{
		// TO-DO: Add controller
	}

	CMC->run();
}

void Trial::runProbeReporter()
{
	// Remove the residual and reserve actuators from the controls file. They are not part of the model and were only required for the RRA and CMC tools
	std::string controls_filepath = "Results/" + m_name + "/" + m_name + "_controls.sto";
	OpenSim::TimeSeriesTable controls = OpenSim::TimeSeriesTable(controls_filepath);
	for (std::size_t i = 0; i < controls.getNumColumns();)
	{
		std::string label = controls.getColumnLabel(i);
		if (label == "FX" || label == "FY" || label == "FZ" || label == "MX" || label == "MY" || label == "MZ" || label.find("reserve") != std::string::npos)
		{
			controls.removeColumnAtIndex(i);
			continue;
		}

		++i;
	}
	OpenSim::STOFileAdapter::write(controls, controls_filepath);

	// Add a ControlSetController to the model and make sure all the probes are enabled
	std::string model_filename = "controller_" + m_model_file.filename().string();
	OpenSim::Model model = OpenSim::Model("Results/" + m_name + "/adjusted_" + m_model_file.filename().string());
	std::unique_ptr<OpenSim::ControlSetController> controller = std::make_unique<OpenSim::ControlSetController>();
	controller->setControlSetFileName(m_name + "_controls.sto");
	model.addController(controller.release());
	for (OpenSim::Probe& probe : model.updComponentList<OpenSim::Probe>())
	{
		probe.setEnabled(true);
	}
	model.print("Results/" + m_name + "/" + model_filename);

	// Configure the Analyze Tool and add the ProbeReporter analysis
	std::filesystem::path opensim_dir = "../../";
	std::unique_ptr<OpenSim::AnalyzeTool> probe_reporter = std::make_unique<OpenSim::AnalyzeTool>();
	probe_reporter->setModelFilename(model_filename);
	probe_reporter->setStatesFileName(m_name + "_states.sto");
	probe_reporter->setInitialTime(controls.getIndependentColumn().front());
	probe_reporter->setFinalTime(controls.getIndependentColumn().back());
	probe_reporter->setResultsDir(to_string(opensim_dir / "Results" / m_name));
	probe_reporter->setName(m_name);
	probe_reporter->updAnalysisSet().cloneAndAppend(OpenSim::ProbeReporter());

	// Reload then run the tool
	std::string config_file = "Results/" + m_name + "/" + m_name + "_ProbeReporter_configuration.xml";
	probe_reporter->print(config_file);
	probe_reporter = std::make_unique<OpenSim::AnalyzeTool>(config_file);
	probe_reporter->run();
}