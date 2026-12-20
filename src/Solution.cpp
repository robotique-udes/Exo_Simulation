/**
 * @file Solution.cpp
 * @brief Definition of the Solution concrete members
 *
 * @author Samuel Savaria
 * @date 2026-12-13
*/
#include "Solution.hpp"

void Solution::setOrientations(const std::string& p_filename)
{
	OpenSim::TimeSeriesTable_<SimTK::Quaternion> orientationsFile = OpenSim::TimeSeriesTable_<SimTK::Quaternion>(p_filename);

	if (m_imuNames.empty())
	{
		for (std::size_t i = 0; i < orientationsFile.getColumnLabels().size(); ++i)
		{
			m_imuNames.push_back(orientationsFile.getColumnLabel(i));
		}
	}
	
	for (std::size_t i = 0; i < orientationsFile.getIndependentColumn().size(); ++i)
	{
		for (std::size_t j = 0; j < orientationsFile.getColumnLabels().size(); ++j)
		{
			double time = orientationsFile.getIndependentColumn()[i];
			m_orientations[time].push_back(orientationsFile.getDependentColumnAtIndex(j)[i]);
		}
	}
}

void Solution::setLinearAccelerations(const std::string& p_filename)
{
	OpenSim::TimeSeriesTable_<SimTK::Vec3> accelerationsFile = OpenSim::TimeSeriesTable_<SimTK::Vec3>(p_filename);

	if (m_imuNames.empty())
	{
		for (std::size_t i = 0; i < accelerationsFile.getColumnLabels().size(); ++i)
		{
			m_imuNames.push_back(accelerationsFile.getColumnLabel(i));
		}
	}

	for (std::size_t i = 0; i < accelerationsFile.getIndependentColumn().size(); ++i)
	{
		for (std::size_t j = 0; j < accelerationsFile.getColumnLabels().size(); ++j)
		{
			double time = accelerationsFile.getIndependentColumn()[i];
			m_linearAccelerations[time].push_back(accelerationsFile.getDependentColumnAtIndex(j)[i]);
		}
	}
}

void Solution::setAngularVelocity(const std::string& p_filename)
{
	OpenSim::TimeSeriesTable_<SimTK::Vec3> velocityFile = OpenSim::TimeSeriesTable_<SimTK::Vec3>(p_filename);

	if (m_imuNames.empty())
	{
		for (std::size_t i = 0; i < velocityFile.getColumnLabels().size(); ++i)
		{
			m_imuNames.push_back(velocityFile.getColumnLabel(i));
		}
	}

	for (std::size_t i = 0; i < velocityFile.getIndependentColumn().size(); ++i)
	{
		for (std::size_t j = 0; j < velocityFile.getColumnLabels().size(); ++j)
		{
			double time = velocityFile.getIndependentColumn()[i];
			m_angularVelocity[time].push_back(velocityFile.getDependentColumnAtIndex(j)[i]);
		}
	}
}

const std::vector<std::string>& Solution::getNames() { return m_imuNames; }
const std::vector<SimTK::Quaternion>& Solution::getOrientation(double p_time) { return m_orientations[p_time]; }
const std::vector<SimTK::Vec3>& Solution::getLinearAcceleration(double p_time) { return m_linearAccelerations[p_time]; }
const std::vector<SimTK::Vec3>& Solution::getAngularVelocity(double p_time) { return m_angularVelocity[p_time]; }