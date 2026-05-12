#include "usisim.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>

using namespace Components;

namespace USI
{
    /**
     * The telemetry package of the SW component is given by a collection of member variables of this class that are registered as components
     * of the telemetry package. The registration of a member variable is performed by a specific method call of "RegisterTM".
     *
     * Each member variable can be registered by performing the call of
     *
     * RegisterTM(type_id, type_size, num_of_elements, var_name, &m_member_variable)
     *
     * Here type_id is one of the type-defining constants:
     *     BOOL_TYPE,CHAR_TYPE,UNSIGNED_CHAR_TYPE,BYTE_TYPE,UNSIGNED_BYTE_TYPE,SHORT_TYPE,UNSIGNED_SHORT_TYPE,INT_TYPE,UNSIGNED_INT_TYPE,
     *     FLOAT_TYPE,DOUBLE_TYPE,SCALAR_STR_TYPE,POINTER_TYPE
     * type_size is the corresponding size of a single cell of this telemetry entry.
     * num_of_elements gives the number of cells if an array shall be represented
     * var_name is a character string that provides a symboic name for this TM entry and finally the last parameter gives the address to the
     * member variable.
     *
     * After defining a telemetry package in this method, no further activity has to be done.
     * Packaging and telemetry submission is done automatically by the S/W component.
     * \return              A result of this method is given in the standard result format given by TComponentResult which is an
     *                      integer>=0 in case of SUCCESS or \< 0 in case of an error where the result encodes the error code.
     */

    TComponentResult CUSISim::DefineTelemetry(void)
    {
        TComponentResult result = SUCCESS;
        TString subsystems[MAX_NUM_OF_USIS] = {"BODY","ARM1","ARM2"};
        TChar buffer[MAX_BUFFER_SIZE];
        for (int i=0; i<3; i++)
        {
            /// Device opened
            sprintf(buffer,"%s_SI_OPEN",subsystems[i]);
            RegisterTM(BOOL_TYPE, sizeof(TBool), 1, 1, m_component_abbreviation, buffer, &m_opened[i], result);
            /// CAN Connection Status
            sprintf(buffer,"%s_CAN_CONNECTION",subsystems[i]);
            RegisterTM(INT_TYPE, sizeof(TInt), 1, 1, m_component_abbreviation, buffer, &m_connection_status[i], result);
            /// SI state
            sprintf(buffer,"%s_SI_STATE",subsystems[i]);
            RegisterTM(INT_TYPE, sizeof(TInt), 1, 1, m_component_abbreviation, buffer, &m_usi_state[i], result);
            /// SI error
            sprintf(buffer,"%s_ERROR",subsystems[i]);
            RegisterTM(INT_TYPE, sizeof(TInt), 1, 1, m_component_abbreviation, buffer, &m_usi_errors[i], result);
            /// CAN status
            sprintf(buffer,"%s_CAN_STATUS",subsystems[i]);
            RegisterTM(SHORT_TYPE, sizeof(TShort), 1, 1, m_component_abbreviation, buffer, &m_can_configuration[i], result);
            /// Switches
            sprintf(buffer,"%s_SWITCHES",subsystems[i]);
            RegisterTM(SHORT_TYPE, sizeof(TShort), 1, 1, m_component_abbreviation, buffer, &m_switches[i], result);
            /// Proximity Sensors
            sprintf(buffer,"%s_PROXIMITY",subsystems[i]);
            RegisterTM(SHORT_TYPE, sizeof(TShort), 1, 1, m_component_abbreviation, buffer, &m_proximity_sensor_status[i], result);
            /// Motor spped [RPM]
            sprintf(buffer,"%s_SPEED",subsystems[i]);
            RegisterTM(DOUBLE_TYPE, sizeof(TDouble), 1, 1, m_component_abbreviation, buffer, &m_motor_speed[i], result);
            /// Motor voltage [V]
            sprintf(buffer,"%s_VOLTAGE",subsystems[i]);
            RegisterTM(DOUBLE_TYPE, sizeof(TDouble), 1, 1, m_component_abbreviation, buffer, &m_voltage[i], result);
            /// Heartbeat counter
            sprintf(buffer,"%s_HEARTBEAT",subsystems[i]);
            RegisterTM(INT_TYPE, sizeof(TInt), 1, 1, m_component_abbreviation, buffer, &m_heartbeat[i], result);
            /// Power Connection Status
            sprintf(buffer,"%s_POWER_CONNECTION",subsystems[i]);
            RegisterTM(INT_TYPE, sizeof(TInt), 1, 1, m_component_abbreviation, buffer, &m_power_connection_status[i],
                       result);
        }
        if (result != SUCCESS)
        {
            Log(ERRORLVL, "Error (%d) during telemetry definition: %s", GetLastResult(), GetLastErrorMessage());
            return GetLastResult();
        }
        else
        {
            return result;
        }
    }

} // namespace USI



