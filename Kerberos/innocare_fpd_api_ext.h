#ifndef SDK_INNOCARE_FPD_API_EXT_H
#define SDK_INNOCARE_FPD_API_EXT_H

#include "innocare_fpd_api.h"

#define INX_API __declspec(dllexport)

#ifdef __cplusplus
extern "C" {
#endif
	typedef enum {
		FpdSpecPropAll = (1UL << 0)			/**< All FPD specifications */
		, FpdSpecPropModel = (1UL << 1)		/**< FAC: FPD model */
		, FpdSpecPropSerial = (1UL << 2)	/**< FAC: FPD serial */
		, FpdSpecPropSysVer = (1UL << 3)	/**< RO: FPD system version */
		, FpdSpecPropSubVer = (1UL << 4)	/**< RO: FPD sub system version */
		, FpdSpecPropFpgaVer = (1UL << 5)	/**< RO: FPD Fpga bitstream version */
		, FpdSpecPropWidth = (1UL << 6)		/**< FAC: FPD resolution width */
		, FpdSpecPropHeight = (1UL << 7)	/**< FAC: FPD resolution height */
		, FpdSpecPropStartX = (1UL << 8)	/**< FAC: Start position of x-axis */
		, FpdSpecPropStartY = (1UL << 9)	/**< FAC: Start position of y-axis */
		, FpdSpecPropMaxWidth = (1UL << 10)	/**< FAC: Max width of image data */
		, FpdSpecPropMaxHeight = (1UL << 11)/**< FAC: Max height of image data */
		, FpdSpecPropNumRoic = (1UL << 12)	/**< FAC: Number of read out IC */
		, FpdSpecPropNumGate = (1UL << 13)	/**< FAC: Number of gate driver */
		, FpdSpecPropNumFrame = (1UL << 14)	/**< RO: Maximum number of frames for each acquisition */
		, FpdSpecPropFea = (1UL << 15)		/**< RO: Other optional features */
		, FpdSpecPropDriver = (1UL << 16)	/**< RO: Driver id */
		, FpdSpecPropImgPara = (1UL << 17)	/**< RO: Image parameter */
		, FpdSpecPropEthMac = (1UL << 18)	/**< FAC: Ethernet MAC, reboot to take effect */
	} InxFpdSpecProp;

	typedef enum {
		IdaEventIdFacCfgFpd = 0x90		
	} IdaEventIdFac;

	typedef enum {
		InxFWTypeKernel = 1,            /**< Kernel binary file */
		InxFWTypeSystem,				/**< System binary file */
		InxFWTypeFpga,					/**< Fpga binary file */
		InxFWTypeAPP,					/**< Application binary file */
		InxFWTypeSubsys,				/**< Subsystem HEX file */
	} InxFWType;

	typedef struct InxAllFpdSpec_ {
		char model[INX_MODEL_LEN + 1];	    /**< model name (ASCIIZ) */
		char serial[INX_SERIAL_LEN + 1];	/**< serial number (ASCIIZ) */
		unsigned char sysVer[2];                    /**< Main system version, byte0: major, byte1:minor*/
		unsigned char subVer[2];                    /**< Sub system version, byte0: major, byte1:minor */
		unsigned char fpgaVer[2];                   /**< FPGA bitstream version, byte0: major, byte1:minor */
		unsigned char numRoic;                      /**< Number of read out IC */
		unsigned char numGate;                      /**< Number of gate */
		unsigned short imgWidth;                    /**< Width of FPD resolution */
		unsigned short imgHeight;                   /**< Height of FPD resolution */
		unsigned short maxWidth;                    /**< Maximum width */
		unsigned short maxHeight;                   /**< Maximum height */
		unsigned short startX;                      /**< X start */
		unsigned short startY;                      /**< Y start */
		unsigned char driver;                       /**< Driver Id */
		unsigned char numFrame;                     /**< Maximum frames per acuqistion */
		unsigned int features;                      /**< Optional features supported by FPD, bit mask */
		unsigned char ethMac[6];					/**< Mac address of ethernet */
	} InxAllFpdSpec;

	/**
	* @brief    Get all FPD information
	* The function returns immediately with run-time cached FPD information.
	*
	* @param    dIdx            The detector index
	* @param    fpdSpec         struct to retrieve FPD specification
	* @return   IdaResult
	*/
	INX_API int __cdecl InxGetAllFpdSpec(int dIdx, InxAllFpdSpec *fpdSpec);

	/**
	* @brief    Update firmware
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdtUpdateFW argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdtUpdateFW
	* result    result of update firmware
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param    cType			Firmware type(InxFWType)
	* @param    fileName		Firmware file name
	* @param    bulkSize		Bulk Size
	* @return   IdaResult
	*/
	INX_API int __cdecl InxUpdateFirmwareByFile(int dIdx, char cType, const char * fileName, unsigned short bulkSize);

	/**
	* @brief    Update firmware
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdtUpdateFW argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdtUpdateFW
	* result    result of update firmware
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param    cType			Firmware type(InxFWType)
	* @param    fwData			Firmware data
	* @param    dataSize		Firmware data length
	* @param    bulkSize		Bulk Size
	* @return   IdaResult
	*/
	INX_API int __cdecl InxUpdateFirmware(int dIdx, char cType, const char *fwData, const unsigned long dataSize, unsigned short bulkSize);

	/**
	* @brief    Read number of control registers
	* The function returns immediately
	*
	* @param    dIdx            The detector index
	* @param    regNum			Control register number
	* @return   IdaResult
	*/
	INX_API int __cdecl InxReadlControlRegisterNum(int dIdx, unsigned short *regNum);

	/**
	* @brief    Read all control register value
	* The function returns immediately
	*
	* @param    dIdx            The detector index
	* @param    regNum			Control register number
	* @param    reg				Control register value
	* @return   IdaResult
	*/
	INX_API int __cdecl InxReadAllControlRegister(int dIdx, unsigned short regNum, unsigned short *reg);

	/**
	* @brief    Write all control register value
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdSetControlRegister argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdSetControlRegister
	* result    result of write control register
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param    type			Runtime(0) or default value(1), write default value need enter factory mode
	* @param    regNum			Control register number
	* @param    reg				Control register value
	* @return   IdaResult
	*/
	INX_API int __cdecl InxWriteAllControlRegister(int dIdx, unsigned short type, unsigned short regNum, unsigned short *reg);

	/**
	* @brief    Read control register value
	* The function returns immediately
	*
	* @param    dIdx            The detector index
	* @param    regID			Control register (1~ControlRegisterNum)
	* @param    reg				Control register value
	* @return   IdaResult
	*/
	INX_API int __cdecl InxReadControlRegister(int dIdx, unsigned short regID, unsigned short *reg);

	/**
	* @brief    Write control register value
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdSetControlRegister argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdSetControlRegister
	* result    result of write control register
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param    type			Runtime(0) or default value(1), write default value need enter factory mode
	* @param    regID			Control register (1~ControlRegisterNum)
	* @param    reg				Control register value
	* @return   IdaResult
	*/
	INX_API int __cdecl InxWriteControlRegister(int dIdx, unsigned short type, unsigned short regID, unsigned short reg);

	/**
	* @brief    Read number of ROIC registers
	* The function returns immediately
	*
	* @param    dIdx            The detector index
	* @param    regNum			ROIC register number
	* @return   IdaResult
	*/
	INX_API int __cdecl InxReadRoicRegisterNum(int dIdx, unsigned short *regNum);

	/**
	* @brief    Read all ROIC register value
	* The function returns immediately
	*
	* @param    dIdx            The detector index
	* @param    regNum			ROIC register number
	* @param    reg				ROIC register value
	* @return   IdaResult
	*/
	INX_API int __cdecl InxReadAllRoicRegister(int dIdx, unsigned short regNum, unsigned short *reg);

	/**
	* @brief    Write all ROIC register value
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdSetRoicRegister argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdSetRoicRegister
	* result    result of write control register
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param    regNum			ROIC register number
	* @param    reg				ROIC register value
	* @return   IdaResult
	*/
	INX_API int __cdecl InxWriteAllRoicRegister(int dIdx, unsigned short regNum, unsigned short *reg);

	/**
	* @brief    Read number of ACLK registers
	* The function returns immediately
	*
	* @param    dIdx            The detector index
	* @param    regNum			ACLK register number
	* @return   IdaResult
	*/
	INX_API int __cdecl InxReadlAclkRegisterNum(int dIdx, unsigned short *regNum);

	/**
	* @brief    Read all ACLK register value
	* The function returns immediately
	*
	* @param    dIdx            The detector index
	* @param    regNum			ACLK register number
	* @param    reg				ACLK register value
	* @return   IdaResult
	*/
	INX_API int __cdecl InxReadAllAclkRegister(int dIdx, unsigned short regNum, unsigned char *reg);

	/**
	* @brief    Write all ACLK register value
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdSetAclkRegister argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdSetAclkRegister
	* result    result of write control register
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param    regNum			ACLK register number
	* @param    reg				ACLK register value
	* @return   IdaResult
	*/
	INX_API int __cdecl InxWriteAllAclkRegister(int dIdx, unsigned short regNum, unsigned char *reg);

	/**
	* @brief    Restore configuration
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdRestoreConfiguration argument is invoked.
	*
	* The configuration will apply after the system reboot.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdRestoreConfiguration
	* result    result of restore configuration
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param    type			The type of restoring configuration (0 : Panel and Image, 1 : Fpga registor)
	* @return   IdaResult
	*/
	INX_API int __cdecl InxSysRestoreConf(int dIdx, short type);

#ifdef __cplusplus
}
#endif

#endif
