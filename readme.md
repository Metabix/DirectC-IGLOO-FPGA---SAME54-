![Microchip logo](https://raw.githubusercontent.com/wiki/Microchip-MPLAB-Harmony/Microchip-MPLAB-Harmony.github.io/images/microchip_logo.png)

# NGC-MCU-FPGA

### Block Diagram
![Block diagram](NGC.png)

### Hardware connection
![schematic](schematic.png)


### [DirectC Software](https://www.microchip.com/en-us/products/fpgas-and-plds/fpga-and-soc-design-tools/programming-and-debug/directc)
- DirectC software helps with direct and indirect memory program for FPGAs. (in system Programming for Microchip devices)
- In this progject we will be programming [IGLOO nano Starter Kit](https://www.microchip.com/en-us/development-tool/agln-nano-kit), which is a dev kit that consist of [AGLN250](https://www.microchip.com/en-us/product/agln250v2). 
- The system/device in the project is SAME54 dev board. The requirements as per the directC userguide is as follows:
    - Control logic
    - JTAG interface to the target device
    - Access to the data file containing the programming data
    - Memory to store and run JTAG-DirectC code.
Note: SAME54 board satisfies all these requirements, the jtag interface need not be a JTAG port. You can use GPIO pins on the MCU board and connect it to the JTAG pins of the FPGA board.
- DirectC has support for other generation of FPGA boards, in this project we are just focusing on AGLN250. This falls under the G3 support of directC.
- DirectC offers direct Access to Memory / Indirect Access to Memory Program. In this project we will focus on Direct Access to Memory as the DAT file will be on the SAME54. 
- Generation of DAT file is provided in the userguide. 
- Once you have the dat file, convert into the binary format and place it DirectC dpcom.c (Procedure is shown in later steps)
- Define the TCK, TDI, TMS, TRST, TDO pins in the dpuser.h of the DirectC file.
- Modify the JTAG functions according to the SAME54 board. (refer to 3.2.2 section of user guide)


## DirectC File structure
```
DirectC Structure
│  
└───DirectC (header files)
│   │   dpalg.h
│   │   dpcom.h
│   │   dpuser.h
│   │   dputil.h
│   │   
│   └───G3Algo
│   │   │   dpcore.h
│   │   │   dpfrom.h
│   │   │   dpG3alg.h
│   │   │   dpnvm.h
│   │   │   dpsecurity.h
│   │
│   └─── JTAG
│   │   │   dpchain.h
│   │   │   dpjtag.h
│   │
└───DirectC (source files)
    │   dpalg.c
    │   dpcom.c
    │   dpuser.c
    │   dputil.c
    │   
    └───G3Algo
    │   │   dpcore.c
    │   │   dpfrom.c
    │   │   dpG3alg.c
    │   │   dpnvm.c
    │   │   dpsecurity.c
    │
    └─── JTAG
        │   dpchain.c
        │   dpjtag.c
```

| File | Info |
| -------------------------- | ------- |
| DPUSER.C and DPUSER.H |These files contain hardware interface functions and require user modification. |
| DPCOM.C and DPCOM.H         |   These files contain memory interface functions and require user modification.      |
|    DPALG.C and DPALG.H      |  dpalg.c contains the main entry function dp_top. dpalg.h contains definitions of all the STAPL actions and their corresponding codes.  |
|   DPG3ALG.C and DPG3ALG.H       |   dpG3alg.c contains the main entry function dp_top_g3 and all other functions common to AGL, AFS, A3PL, A3PEL, A3P/E, and A2F families. dpG3alg.h contains compile options pecific to AGL, AFS, A3PL, A3PEL, A3P/E, and A2F families. User modification may be required.      |
|     DPCORE.C and DPCORE.H     |    Files that contain the specific functions to support array erase, program and verifyactions of AGL, AFS, A3PL, A3PEL, A3P/E and A2F families.     |
|  DPFROM.C and DPFROM.H |    Files that contain the specific functions to support FROM erase, program and verifyactions of AGL, AFS, A3PL, A3PEL, A3P/E and A2F families.     |
| DPNVM.C and DPNVM.H |  Files that contain the specific functions to support NVM program and verify actions of AFS and A2F families. |
| DPJTAG.C and DPJTAG.H |  The JTAG related functions are declared in dpjtag.h and implemented in dpjtag.c. |
| DPUTIL.C and DPUTIL.H  |  These files contain utility functions needed in the JTAG-DirectC code |


### Steps
1. #### Connections
    - Set 4 pins as GPIO output and one pin as GPIO input (SDO) for the MCU.
    - Connect the rest of the JTAG pins as shown in "Hardware connection" section. 

2. #### Adding the DAT file 
    - Convert the DAT file to HEX format, find total number of bytes in the dat file.
    - Create an array of DAT file size that you found. <br>
        Ex: <b>const char __attribute__((space(prog))) dat[239535] = { 0x44, 0x65, 0x73, 0x69, 0x67, ...} </b>

3. #### Checking if the MCU can read the DAT file
    - After Adding DirectC files to your project, in your main.c you can call the functions below to test.
        - " dp_check_and_get_image_size() " checks the DAT image. Prompts "not valid" if its wrong.
        - " dp_check_image_crc() " does CRC check on the DAT image and verifies if its right, If its wrong the HEX file / DAT file is corrupted.
    
4. #### Programming and Verify FPGA
    - Provide "Action_code = DP_PROGRAM_ACTION CODE" and call dp_top() or dp_perform_action() to program the FPGA.
    - Similarly to Verify the FPGA, change "Action_code = DP_VERIFY_ACTION_CODE" and call call dp_top() or dp_perform_action(). 
    - When the actions are done you should see the prompts on the COM Port.



### Verification Improvements
- With O(0) compiler the verification time was around <b>12 seconds</b>.
- With O(3) we reduced the verification time to <b>6 seconds</b>.
- Optimized dp functions in dp user and dp jtag files (Reduced instructions and function calls), verification time of <b>2.5 seconds </b>achieved.

### Verify System flow
- dp_verify_array() [dpcore.c] - Initiates the verify process <br><br>
- Functions called in dp_verify_array():
    - dp_reset_address() 
    - dp_load_row_data()
    - dp_exe_verify()
    - dp_increment_address() <br><br>
- The main verification process happens in the last three functions which are called in the foor loop in dp_verify_array()

Lets look into these functions individually:<br>
1. <b>dp_load_row_data(void)</b>
```
void dp_load_row_data(void)
{
    DPUCHAR count1 = 0u;
    DPUCHAR tms_bits1 = 0u;
    /* Load one row of FPGA Array data  */
    opcode = ISC_DATA_SHIFT;
    IRSCAN_in();
    
    for ( SDNumber = 1u; SDNumber <= device_SD; SDNumber++ )
    {
        for ( global_ulong1 = 1u; global_ulong1 <= 8u; global_ulong1++ )
        {
            //dp_get_and_DRSCAN_in(datastream_ID, ARRAY_ROW_LENGTH, DataIndex);
            
                //goto_jtag_state(JTAG_SHIFT_DR,0u);
                if((current_jtag_state == JTAG_TEST_LOGIC_RESET) || (current_jtag_state == JTAG_RUN_TEST_IDLE))
                {
                    count1 = 4u;
                    tms_bits1 = 0x2u;
                }
                else if ((current_jtag_state == JTAG_PAUSE_IR) || (current_jtag_state == JTAG_PAUSE_DR))
                {
                    count1 = 5u;
                    tms_bits1 = 0x7u;
                }
                for (global_jtag_i = 0u; global_jtag_i < count1; global_jtag_i++)
                {
                  dp_jtag_tms(tms_bits1&0x1u);
                  tms_bits1 >>= 1u;
                }
                current_jtag_state =  JTAG_SHIFT_DR;
                
                dp_get_and_shift_in(datastream_ID, ARRAY_ROW_LENGTH, DataIndex);              
                
                //goto_jtag_state(JTAG_PAUSE_DR,0u);
                count1 = 1u;
                tms_bits1 = 0x0u;
                for (global_jtag_i = 0u; global_jtag_i < count1; global_jtag_i++)
                {
                  dp_jtag_tms(tms_bits1&0x1u);
                  tms_bits1 >>= 1u;
                }
                current_jtag_state =  JTAG_PAUSE_DR; 
                
                //goto_jtag_state(JTAG_RUN_TEST_IDLE,1);
                count1 = 3u;
                tms_bits1 = 0x3u;
                for (global_jtag_i = 0u; global_jtag_i < count1; global_jtag_i++)
                {
                  dp_jtag_tms(tms_bits1&0x1u);
                  tms_bits1 >>= 1u;
                }
                current_jtag_state =  JTAG_RUN_TEST_IDLE;
                for (global_jtag_i=0u; global_jtag_i < 1; global_jtag_i++)
                {
                PORT_REGS->GROUP[2].PORT_OUTCLR = ((uint32_t)3U << 30U);
                GPIO_PC30_Set();		// set TCK high	
                }

            DataIndex = DataIndex + ARRAY_ROW_LENGTH;
        }
    }
 
    return;
} 
```
- If you look at dp_load_row_data
    - It has a nested for loop. (first for loop runs for 4 times, the next for loop runs for 8 times)
    - In every for loop it performs dp_get_and_DRSCAN_in().
    - The JTAG states move in the order below in the nested for loop:
    > JTAG_SHIFT_DR > JATG_PAUSE_DR > JTAG_RUN_TEST_IDLE 
    - We can see the same when in the scope plot.

2. <b>dp_exe_verify</b>
```
void dp_exe_verify(void)
{
    /* Verify0 */
    opcode = ISC_VERIFY0;
    IRSCAN_in();
    DRSCAN_in(0u, 2u, &bol_eol_verify);
    goto_jtag_state(JTAG_RUN_TEST_IDLE,ISC_VERIFY0_CYCLES);                     //goto_jtag_state 1 - 1 cycle
    dp_delay(ISC_VERIFY0_DELAY);
    
    dp_poll_device();
    if (error_code != DPE_SUCCESS)
    {
        #ifdef ENABLE_DISPLAY
        dp_display_text("\r\nVerify 0 failed\r\nRow Number : "); 
        dp_display_value(((DPULONG)RowNumber - 1u), DEC);
        #endif
        error_code = DPE_CORE_VERIFY_ERROR;
    }
    
    if (error_code == DPE_SUCCESS)
    {
        opcode = ISC_VERIFY0;
        IRSCAN_in();
        DRSCAN_in(0u, 2u, &bol_eol_verify);
        
        DRSCAN_out(2u, &bol_eol_verify, &global_uchar1);
        if ((global_uchar1 & 0x3U) != 0U)
        {
            #ifdef ENABLE_DISPLAY
            dp_display_text("\r\nVerify 0 failed\r\nRow Number : "); 
            dp_display_value((DPULONG)RowNumber - 1U, DEC);
            #endif
            error_code = DPE_CORE_VERIFY_ERROR;
        }
    }
    
    
    /* Verify1 */
    if (error_code == DPE_SUCCESS)
    {
        opcode = ISC_VERIFY1;
        IRSCAN_in();
        DRSCAN_in(0u, 2u, &bol_eol_verify);
        goto_jtag_state(JTAG_RUN_TEST_IDLE,ISC_VERIFY1_CYCLES);
        dp_delay(ISC_VERIFY1_DELAY);
        
        dp_poll_device();
        if (error_code != DPE_SUCCESS)
        {
            #ifdef ENABLE_DISPLAY
            dp_display_text("\r\nVerify 1 failed\r\nRow Number : "); 
            dp_display_value((DPULONG)RowNumber - 1U,DEC);
            #endif
            error_code = DPE_CORE_VERIFY_ERROR;
        }
    }
    
    if (error_code == DPE_SUCCESS)
    {
        opcode = ISC_VERIFY1;
        IRSCAN_in();
        DRSCAN_in(0u, 2u, &bol_eol_verify);
        
        DRSCAN_out(2u, &bol_eol_verify, &global_uchar1);
        if ((global_uchar1 & 0x3U) != 0U)
        {
            #ifdef ENABLE_DISPLAY
            dp_display_text("\r\nVerify 1 failed\r\nRow Number : "); 
            dp_display_value((DPULONG)RowNumber - 1u, DEC);
            #endif
            error_code = DPE_CORE_VERIFY_ERROR;
        }
    }
    return;
}
```
3. <b>dp_increment_address</b>
```
void dp_increment_address(void)
{
    
    opcode = ISC_INCREMENT;
    IRSCAN_in();
    global_uchar1 = 3u;
    DRSCAN_in(0u, 2u, &global_uchar1);
    goto_jtag_state(JTAG_RUN_TEST_IDLE,1);
    
    
    return;
}
```

### Questions to be addressed
- Why is Shift-DR states having 1.84us / 920 delay?
 > If you look at dp_load_row_data function, After moving to Shift-DR state, there is a memory read function called, this is largely what's causing the delay. 
- Why is RunTestIdle states having 640ns / 2.3us delay? Why is Exit1-DR states having 520ns /1.04us delay?
> After taking a look at the code (dp_load_row_data) on JTAG_PAUSE and JTAG_RUN_TEST_IDLE, the TMS and TCK pins are just supposed to toggle, Cant seem to find why there is a delay there.
- Make TDO, TDI, TCK, TMS all run on one port.
 > TMS and TCK are currently in the same port. with dpjatg.c functions, the TDO and TDI change according to coditional statement. Hence running all on one port wont make any improvement in reducing the instructions.