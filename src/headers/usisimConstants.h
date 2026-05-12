#ifndef USISIM_CONSTANTS_H
#define USISIM_CONSTANTS_H


namespace USI
{
    // Maximum number of USIs
    const int MAX_NUM_OF_USIS  = 3;
    // Maximum number of temperature sensors
    const int MAX_TEMP_SENSORS = 10;

    // States of the USIs
    const int USIPowerOffState    = 0;
    const int USIStandbyState     = 1;
    const int USIOperationalState = 2;
    const int USILatchedState     = 3;
    const int USIFullyConnected   = 4;
    const int USIErrorState       = 5;
    // Simulation states of the USIs
    const int USIDetached         = 0;
    const int USIAttached         = 1;

    // Command declarations. Each S/W component has a certain index offset (here e.g. 50) and each command
    // provided by this command is given by a unique index.
    const int CMD_USI_OFFSET     = 100;
    const int CMD_OPEN_CAN_SI    = CMD_USI_OFFSET+1;
    const int CMD_CLOSE_CAN_SI   = CMD_USI_OFFSET+2;
    const int CMD_RESET_SI_ERROR = CMD_USI_OFFSET+3;
    const int CMD_PREPARE_SI     = CMD_USI_OFFSET+4;
    const int CMD_STANDBY_SI     = CMD_USI_OFFSET+5;
    const int CMD_STOP_SI        = CMD_USI_OFFSET+6;
    const int CMD_LATCH_SI       = CMD_USI_OFFSET+7;
    const int CMD_UNLATCH_SI     = CMD_USI_OFFSET+8;
    const int CMD_CONNECT_SI     = CMD_USI_OFFSET+9;
    const int CMD_DISCONNECT_SI  = CMD_USI_OFFSET+10;
}

#endif // USISIM_CONSTANTS_H
