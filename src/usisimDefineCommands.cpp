#include "usisim.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>

using namespace Components;

namespace USI
{
    /**
     * This method registers all command callbacks that can be processed by the S/W component implemented by this class.
     * The registration of a command callback is performed via different MACRO calls. The MACRO calls define the callback method,
     * the command ID (given by a unique integer number) and the corresponding signature of the command. Following MACROS are available, where
     * CmdMethod is a class method of CUSISim with a specific signature and where CMD_IDX is the unique command ID usually given by
     * pre-processor define given in usisim.h.
     *
     * DEFINE_COMMAND(CUSISim, CmdMethod, CMD_IDX, ...) and
     * DEFINE_VAR_COMMAND(CUSISim, CmdMethod, CMD_IDX, ...): Both macros defines CmdMethod as a method of the following signature:
     *     TComponentResult CUSISim::CmdMethod(TInt sender_id, TContextID context,TInt numArguments, CScalar *arguments);
     *
     *     If a command is received, the incoming receiver ID is compared with the current component ID and if it fits the command ID is compared to the IDs
     *     of the registered callbacks and commands. If the callback was registered with DEFINE_COMMAND the number of arguments and the signature
     *     of the command has to be identical of the give n argument types. If the command and the callback were registered with DEFINE_VAR_COMMAND the
     *     test of the signature is skipped and left to the implementation of the command callback. This allows a more flexible argument list handling.
     *
     *     The macro ellipsis "..." is usually used to define the signature as a list of data type constants. Allowed data types are given by:
     *
     *     BOOL_TYPE,CHAR_TYPE,UNSIGNED_CHAR_TYPE,BYTE_TYPE,UNSIGNED_BYTE_TYPE,SHORT_TYPE,UNSIGNED_SHORT_TYPE,INT_TYPE,UNSIGNED_INT_TYPE,
     *     FLOAT_TYPE,DOUBLE_TYPE,SCALAR_STR_TYPE,POINTER_TYPE
     *
     *     If the data type of a specific parameter shall be left open and managed by the callback method, then the data type UNKNOWN_TYPE can be used as well.
     *
     * DEFINE_BINARY_COMMAND(CUSISim, CmdMethod, CMD_IDX): This macro defines CmdMethod as a method of the following signature:
     *     TComponentResult CUSISim::CmdMethod(TInt sender_id, TContextID context,TInt size, TPtr message)
     *
     *     This macro allows the definition of commands that receive binary packages as parameters. The binary package is given by "size" bytes and the
     *     data is stored in a memory block given by the pointer "message".
     *
     * The context ID in the callbacks is an additional parameter that can be used to provide additional information (e.g. the task-id if the sender or
     * receiver is the task controller).
     *
     * If two S/W components of the functional layer shall directly communicate, e.g. in order to
     * establish a fast and direct communication link for fast closed loop control, then a publish/subscriber
     * connection can be established. For this purpose, the DEFINE_PUBLISHER() macro was defined.
     *
     * DEFINE_PUBLISHER(CUSISim,PublishMethod,"TOPICNAME"): This macro defines a publisher
     *     method *PublishMethod* that is called in each Update() cycle whenever a subscriber was connected to this publisher.
     *     The publisher method receives the topic name and the process ID and a command ID.
     *     Depending on the name of the TOPIC it will decide if and what should be sent to the subscriber.
     *     The generated data can then be sent to the process with ID *pid* where the command ID *command*
     *     will be used to deliver the requested data to the right command on subscriber side.
     *
     * The establishment of subscribers is usually performed by a call to the CMD_SUBSCRIBE command where
     * a new subscriber is introduced to the base class which will in turn call the connected publish method in the next update cycle.
     * This allows e.g. the fast implementation of a provision of sensor data to another process that
     * used this data to compute further oututs (e.g. an image processing component or a closed-loop-controller).
     *
     * \return              A result of this method is given in the standard result format given by TComponentResult which is an
     *                      integer>=0 in case of SUCCESS or \< 0 in case of an error where the result encodes the error code.
     */
    TComponentResult CUSISim::DefineCommands(void)
    {
        DEFINE_COMMAND(CUSISim,CmdResetSIError,CMD_RESET_SI_ERROR, SCALAR_STR_TYPE)
        DEFINE_COMMAND(CUSISim,CmdPrepareSI,CMD_PREPARE_SI, SCALAR_STR_TYPE)
        DEFINE_COMMAND(CUSISim,CmdStandbySI,CMD_STANDBY_SI, SCALAR_STR_TYPE)
        DEFINE_COMMAND(CUSISim,CmdStopSI,CMD_STOP_SI, SCALAR_STR_TYPE)
        DEFINE_COMMAND(CUSISim,CmdLatchSI,CMD_LATCH_SI, SCALAR_STR_TYPE)
        DEFINE_COMMAND(CUSISim,CmdUnlatchSI,CMD_UNLATCH_SI, SCALAR_STR_TYPE)
        DEFINE_COMMAND(CUSISim,CmdConnectSI,CMD_CONNECT_SI, SCALAR_STR_TYPE)
        DEFINE_COMMAND(CUSISim,CmdDisconnectSI,CMD_DISCONNECT_SI, SCALAR_STR_TYPE)
        return SUCCESS;
    }

    /**
    * This method implements a command callback of a telecommand for the SIROM standard interconnect.
    * This telecommand resets any internal error state.
    * It does not require any argument!
    *
    * \param sender_id     The S/W component ID of the sender that published this command call
    * \param context       The context ID is an additional integer value taht can be used by sender and receiver to exchange further
    *                      information. The script ID of the task controller could be an example.
    * \param numArguments  This gives the number of arguments. The number of arguments is limited by MAX_COMMAND_ARGUMENTS.
    * \param arguments     This is an array of a number of scalar data types represented by the union CScalar.
    * \return              A result of this method is given in the standard result format given by TComponentResult which is an
    *                      integer>=0 in case of SUCCESS or \< 0 in case of an error where the result encodes the error code.
    */
    TComponentResult CUSISim::CmdResetSIError(TInt sender_id,TContextID context,TInt numArguments,CScalar *arguments)
    {
        // Reset any internal error of the SI
        // ...
        Log(WARNLVL, "Dummy function - CmdResetSIError not implemented for simulation.");
        return SUCCESS;
    }
    /**
    * This method implements a command callback of a telecommand for the SIROM standard interconnect.
    * This telecommand prepares the SI by switching from STANDBY to LATCHED state.
    * It does not require any argument!
    *
    * \param sender_id     The S/W component ID of the sender that published this command call
    * \param context       The context ID is an additional integer value taht can be used by sender and receiver to exchange further
    *                      information. The script ID of the task controller could be an example.
    * \param numArguments  This gives the number of arguments. The number of arguments is limited by MAX_COMMAND_ARGUMENTS.
    * \param arguments     This is an array of a number of scalar data types represented by the union CScalar.
    * \return              A result of this method is given in the standard result format given by TComponentResult which is an
    *                      integer>=0 in case of SUCCESS or \< 0 in case of an error where the result encodes the error code.
    */
    TComponentResult CUSISim::CmdPrepareSI(TInt sender_id,TContextID context,TInt numArguments,CScalar *arguments)
    {
        // Perform state transition from STANDBY to LATCHED state
        // ...
        Log(WARNLVL, "Dummy function - CmdPrepareSI not implemented for simulation.");
        return SUCCESS;
    }
    /**
    * This method implements a command callback of a telecommand for the SIROM standard interconnect.
    * This telecommand switches to the STANDBY state of the SI.
    * It does not require any argument!
    *
    * \param sender_id     The S/W component ID of the sender that published this command call
    * \param context       The context ID is an additional integer value taht can be used by sender and receiver to exchange further
    *                      information. The script ID of the task controller could be an example.
    * \param numArguments  This gives the number of arguments. The number of arguments is limited by MAX_COMMAND_ARGUMENTS.
    * \param arguments     This is an array of a number of scalar data types represented by the union CScalar.
    * \return              A result of this method is given in the standard result format given by TComponentResult which is an
    *                      integer>=0 in case of SUCCESS or \< 0 in case of an error where the result encodes the error code.
    */
    TComponentResult CUSISim::CmdStandbySI(TInt sender_id,TContextID context,TInt numArguments,CScalar *arguments)
    {
        // Perform state transition to STANDBY state
        // ...
        Log(WARNLVL, "Dummy function - CmdStandbySI not implemented for simulation.");
        return SUCCESS;
    }
    /**
    * This method implements a command callback of a telecommand for the SIROM standard interconnect.
    * This telecommand stops the current activity of the SI if possible.
    * It does not require any argument!
    *
    * \param sender_id     The S/W component ID of the sender that published this command call
    * \param context       The context ID is an additional integer value taht can be used by sender and receiver to exchange further
    *                      information. The script ID of the task controller could be an example.
    * \param numArguments  This gives the number of arguments. The number of arguments is limited by MAX_COMMAND_ARGUMENTS.
    * \param arguments     This is an array of a number of scalar data types represented by the union CScalar.
    * \return              A result of this method is given in the standard result format given by TComponentResult which is an
    *                      integer>=0 in case of SUCCESS or \< 0 in case of an error where the result encodes the error code.
    */
    TComponentResult CUSISim::CmdStopSI(TInt sender_id,TContextID context,TInt numArguments,CScalar *arguments)
    {
        // Try to stop the current activity...
        // ...
        Log(WARNLVL, "Dummy function - CmdStopSI not implemented for simulation.");
        return SUCCESS;
    }
    /**
    * This method implements a command callback of a telecommand for the universal standard interconnect.
    * This telecommand initiates the latching between active and passive SI if possible.
    * In simulation, attach two rigid bodies together
    * It does not require any argument!
    *
    * \param sender_id     The S/W component ID of the sender that published this command call
    * \param context       The context ID is an additional integer value taht can be used by sender and receiver to exchange further
    *                      information. The script ID of the task controller could be an example.
    * \param numArguments  This gives the number of arguments. The number of arguments is limited by MAX_COMMAND_ARGUMENTS.
    * \param arguments     This is an array of a number of scalar data types represented by the union CScalar.
    * \return              A result of this method is given in the standard result format given by TComponentResult which is an
    *                      integer>=0 in case of SUCCESS or \< 0 in case of an error where the result encodes the error code.
    */
    TComponentResult CUSISim::CmdLatchSI(TInt sender_id,TContextID context,TInt numArguments,CScalar *arguments)
    {
        if (numArguments < 1 || arguments[0].Type() != SCALAR_STR_TYPE)
        {
            Log(ERRORLVL, "CmdLatchSI - Invalid or missing argument");
            return ERROR;
        }
        std::string argument_str = arguments[0].ToString();
        Log(INFOLVL, "CmdLatchSI - Latching to SI: %s", argument_str.c_str());
        std::transform(argument_str.begin(), argument_str.end(), argument_str.begin(),[](unsigned char c)
        {
            return std::tolower(c);
        });
        argument_str = "attach"+argument_str;
        std_msgs::msg::String command;
        command.data = argument_str;
        m_pub_usi_command->publish(command);
        Log(DEBUGLVL, "CmdLatchSI - Command sent with success.");
        return SUCCESS;
    }
    /**
    * This method implements a command callback of a telecommand for the SIROM standard interconnect.
    * This telecommand initiates the unlatching of the active and the passive SI if possible.
    * In simulation, deattach two rigid bodies
    * It does not require any argument!
    *
    * \param sender_id     The S/W component ID of the sender that published this command call
    * \param context       The context ID is an additional integer value taht can be used by sender and receiver to exchange further
    *                      information. The script ID of the task controller could be an example.
    * \param numArguments  This gives the number of arguments. The number of arguments is limited by MAX_COMMAND_ARGUMENTS.
    * \param arguments     This is an array of a number of scalar data types represented by the union CScalar.
    * \return              A result of this method is given in the standard result format given by TComponentResult which is an
    *                      integer>=0 in case of SUCCESS or \< 0 in case of an error where the result encodes the error code.
    */
    TComponentResult CUSISim::CmdUnlatchSI(TInt sender_id,TContextID context,TInt numArguments,CScalar *arguments)
    {
        if (numArguments < 1 || arguments[0].Type() != SCALAR_STR_TYPE)
        {
            Log(ERRORLVL, "CmdUnlatchSI - Invalid or missing argument");
            return ERROR;
        }
        std::string argument_str = arguments[0].ToString();
        Log(INFOLVL, "CmdUnlatchSI - Unlatching SI: %s", argument_str.c_str());
        std::transform(argument_str.begin(), argument_str.end(), argument_str.begin(),[](unsigned char c)
        {
            return std::tolower(c);
        });
        argument_str = "detach"+argument_str;
        std_msgs::msg::String command;
        command.data = argument_str;
        m_pub_usi_command->publish(command);
        Log(DEBUGLVL, "CmdUnlatchSI - Command sent with success.");
        return SUCCESS;
    }
    /**
    * This method implements a command callback of a telecommand for the SIROM standard interconnect.
    * This telecommand performs the state transition from LATCHED state to FULLY_CONNECTED state.
    * It does not require any argument!
    *
    * \param sender_id     The S/W component ID of the sender that published this command call
    * \param context       The context ID is an additional integer value taht can be used by sender and receiver to exchange further
    *                      information. The script ID of the task controller could be an example.
    * \param numArguments  This gives the number of arguments. The number of arguments is limited by MAX_COMMAND_ARGUMENTS.
    * \param arguments     This is an array of a number of scalar data types represented by the union CScalar.
    * \return              A result of this method is given in the standard result format given by TComponentResult which is an
    *                      integer>=0 in case of SUCCESS or \< 0 in case of an error where the result encodes the error code.
    */
    TComponentResult CUSISim::CmdConnectSI(TInt sender_id,TContextID context,TInt numArguments,CScalar *arguments)
    {
        // Perform state transition from LATCHED to FULLY_CONNECTED.
        // ...
        Log(WARNLVL, "Dummy function - CmdConnectSI not implemented for simulation.");
        return SUCCESS;
    }
    /**
    * This method implements a command callback of a telecommand for the SIROM standard interconnect.
    * This telecommand performs the state transition from FULLY_CONNECTED to LATCHED state.
    * It does not require any argument!
    *
    * \param sender_id     The S/W component ID of the sender that published this command call
    * \param context       The context ID is an additional integer value taht can be used by sender and receiver to exchange further
    *                      information. The script ID of the task controller could be an example.
    * \param numArguments  This gives the number of arguments. The number of arguments is limited by MAX_COMMAND_ARGUMENTS.
    * \param arguments     This is an array of a number of scalar data types represented by the union CScalar.
    * \return              A result of this method is given in the standard result format given by TComponentResult which is an
    *                      integer>=0 in case of SUCCESS or \< 0 in case of an error where the result encodes the error code.
    */
    TComponentResult CUSISim::CmdDisconnectSI(TInt sender_id,TContextID context,TInt numArguments,CScalar *arguments)
    {
        // Perform state transition from FULLY_CONNECTED to LATCHED.
        // ...
        Log(WARNLVL, "Dummy function - CmdDisconnectSI not implemented for simulation.");
        return SUCCESS;
    }

} // namespace USI


