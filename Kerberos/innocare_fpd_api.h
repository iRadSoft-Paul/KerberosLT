/** ***************************************************************************
@file
@brief	Detector API: InnoCare Detector API
@date 2018
@copyright InnoCare Corporation
******************************************************************************/

// =========================
// Define
// =========================

#ifndef SDK_INNOCARE_FPD_API_H
#define SDK_INNOCARE_FPD_API_H

#define INX_API __declspec(dllexport)

#define INX_SERIAL_LEN      24
#define INX_MODEL_LEN       24
#define INX_SSID_LEN        32
#define INX_HOST_LEN        20
#define INX_PASSPHRASE_LEN  64
#define INX_IMGKEY_LEN      10
#define INX_MAX_USER_KEY    16
#define INX_PATIENTID_LEN   64

#define INX_FPD_HAS_AED         (1UL << 0)
#define INX_FPD_HAS_WIFI        (1UL << 1)
#define INX_FPD_HAS_SOFTAP      ((1UL << 2) | INX_FPD_HAS_WIFI)

#define INX_SHADOW_LEN		200
#define INX_PUBKEY_LEN		1000

#define INX_HW_IO		16
#define INX_HW_VOLTAGE	16

#ifdef __cplusplus
extern "C" {
#endif

	// =========================
	// Enum
	// =========================
	//=============================================================================
	/** Error code
	*/
	typedef enum {
		InxResultBulkDeny = -108	     /**< The bulk transmition denied */
		, InxResultNotSupport = -107	 /**< No support function */
		, InxResultSaveImage = -106      /**< Save image error */
		, InxResultImage = -105          /**< Invalid Detector image (Calibration/gain/offset/image) */
		, InxResultFile = -104           /**< File transfer (bulk transfer) failed */
		, InxResultCmd = -103            /**< Detector command (request) failed */
		, InxResultCallback = -102       /**< Callback not registered */
		, InxResultBusy = -101           /**< runtime busy */
		, InxResultRuntime = -100        /**< runtime issue */
		, InxResultDisconnect = -16	     /**< link disconnected  */
		, InxResultDuplicated = -15	     /**< data duplicated */
		, InxResultAuth = -14	         /**< invalid authorization */
		, InxResultArg = -13	         /**< invalid arguments */
		, InxResultResource = -12	     /**< resource busy or not found */
		, InxResultFileExisted = -11	 /**< file already exists */
		, InxResultNoSpace = -10	     /**< not enough space */
		, InxResultTimedOut = -9	     /**< operation timed out */
		, InxResultOperation = -8	     /**< can't perform operation */
		, InxResultReadOnly = -7	     /**< read only */
		, InxResultAccess = -6	         /**< invalid access */
		, InxResultRange = -5	         /**< invalid value or over range */
		, InxResultFormat = -4	         /**< invalid format */
		, InxResultMemory = -3	         /**< memory exhausted */
		, InxResultTryAgain = -2         /**< Detector has no response */
		, InxResultError = -1            /**< General error */
		, InxResultOk = 0                /**< Operation complete */
		, InxResultScheOk                /**< Start an async operation successful */
	}InxResult;

	//=============================================================================
	/** Callback identifier
	*/
	typedef enum {
		InxEventIdUnknown = 0
		, InxEventIdInitRuntime
		, InxEventIdTermRuntime
		, InxEventIdDiscover
		, InxEventIdAttachFpd
		, InxEventIdConnect
		, InxEventIdDisconnect
		, InxEventIdDetachFpd
		, InxEventIdSetEthCfg
		, InxEventIdGetEthCfg
		, InxEventIdSetWifiCfg
		, InxEventIdGetWifiCfg
		, InxEventIdApplyNet
		, InxEventIdSetImgModCfg
		, InxEventIdGetImgModCfg
		, InxEventIdEnterExpOper
		, InxEventIdExitExpOper
		, InxEventIdCancelOperMode
		, InxEventIdStartExpAedOneShot
		, InxEventIdExpSwSyncStart
		, InxEventIdExpSwSyncPrepare
		, InxEventIdExpSwSyncExposure
		, InxEventIdStartExpAedRepeat
		, InxEventIdTakeExpManual
		, InxEventIdDischarge
		, InxEventIdReset
		, InxEventIdTransferImage
		, InxEventIdStartCalib
		, InxEventIdCancelCalib
		, InxEventIdGetCalibData
		, InxEventIdSetCalibData
		, InxEventIdGetCalibIndex
		, InxEventIdSetCalibIndex
		, InxEventIdGetState
		, InxEventIdGetDiag
		, InxEventIdSetRtc
		, InxEventIdGetRtc
		, InxEventIdScanWifi
		, InxEventIdGetImageList
		, InxEventIdGetLog
		, InxEventIdReboot
		, InxEventIdGetCalibList
		, InxEventIdNotReachable
		, InxEventIdGetControlRegister
		, InxEventIdSetControlRegister
		, InxEventIdOrientation
		, InxEventIdSshInfo
		, InxEventIdClearSImageData
		, InxEventIdClearUserConfiguration
		, InxEventIdClearSystemLog
		, InxEventIdSetTpAlarm
		, InxEventIdPosition
		, InxEventIdCheckImageStore
		, InxEventIdBulkCancel
		, InxEventIdSetHotSwap
		, InxEventIdSetFuncCtrl
		, InxEventIdGetRoicRegister
		, InxEventIdSetRoicRegister
		, InxEventIdGetAclkRegister
		, InxEventIdSetAclkRegister
		, InxEventIdAccelerometer		
		, InxEventIdGyroscope		
		, InxEventIdMagnetometer	
		, InxEventIdClearCalibrationData
		, InxEventIdStartTomosyn
		, InxEventIdClearAllConfiguration
		, InxEventIdRestoreConfiguration
		, InxEventIdFacCfgSpec = 0x90
		, InxEventIdUpdateFW = 0xFA
		, InxEventIdFactoryMode = 0xFB
	} InxEventId;

	typedef enum {
		InxWifiModeClient = 1,
		InxWifiModeAp
	} InxWifiMode;

	typedef enum {
		InxAuthUnknown = 0,		/**< Not supported */
		InxAuthOpen = 1,		/**< Open system (non-authentication) */
		InxAuthWpa2,			/**< WPA2 personal */
		InxAuthWpa2Eap,			/**< WPA2 enterprise */
		InxAuthWpa,				/**< WPA personal */
		InxAuthWpa3				/**< WPA3 personal */
	} InxAuth;

	typedef enum {
		InxPreferWifi = (1UL << 0),		/**< Prefer wifi connection */
		InxPreferIpv6 = (1UL << 2)		/**< Prefer IPv6 connection */
	} InxPrefer;

	typedef enum {
		InxFpdDhcpClient = (1UL << 0),		/**< DHCP client enabled */
		InxFpdDhcpServer = (1UL << 1)		/**< DHCP server enabled */
	} InxFpdDhcp;

	typedef enum {
		InxFpdModeUnknown = 0x0,
		InxFpdModeNonOper = 0x1,		/**< Non operation state */
		InxFpdModeOperIdle,				/**< configuration is only allowed on this state */
		InxFpdModeOperReset,			/**< Operation: reset mode */
		InxFpdModeOperDiagnosis,		/**< Operaiton: Diagnosis mode */
		InxFpdModeOperDischarge,		/**< Operation: Discharge mode */
		InxFpdModeOperAedOneShot,		/**< Operation: AED mode */
		InxFpdModeOperAedRepeat,		/**< Operation: Continuous AED mode */
		InxFpdModeOperSwSync,			/**< Operation: Software sync mode */
		InxFpdModeSystemUp,				/**< System up */
		InxFpdModeSystemDown,			/**< System down */
		InxFpdModeOperAcquire,			/**< Acquire image directly */
	} InxFpdMode;

	typedef enum {
		InxFpdStateUnknown = 0,			/**< Default value */
		InxFpdStateIdle,				/**< Fpd idle state */
		InxFpdStateBusy,				/**< Fpd busy state */
		InxFpdStateWarning,				/**< Minor error */
		InxFpdStateError,				/**< Fatal error */
		InxFpdStateReady,				/**< Ready for exposure */
		InxFpdStateRun					/**< Operation running */
	} InxFpdState;

	typedef enum {
		InxImgTypeUnknown,              /* Placeholder */
		InxImgTypeRaw16 = 1,            /**< Raw image */
		InxImgTypeRaw16Tb,				/**< Raw image thumbnail */
		InxImgTypeCorrected16,			/**< Corrected image */
		InxImgTypeCorrected16Tb,		/**< Corrected image thumbnail*/
		InxImgTypeOax16,				/**< Offset after expsoure */
		InxImgTypeObx16,				/**< Offset before exposure */
		InxImgTypeDefect8,				/**< Defect map */
		InxImgTypeOffset16,				/**< Offset map */
		InxImgTypeGain32,				/**< Unsigned int(32bit) gain map */
	} InxImgType;

	typedef enum {
		InxLogTypeGsensor,					/**< Metering log of G sensor */
		InxLogTypeTemperature,				/**< Metering log of temperature sensor*/
		InxLogTypeHumidity,					/**< Metering log of humidity sensor */
		InxLogTypePressure,					/**< Metering log of air pressure sensor */
		InxLogTypeMotion,					/**< Metering log of motion sensor */
		InxLogTypeAngle,					/**< Metering log of angle sensor */
		InxLogTypeEvtSub,					/**< Subsystem event log */
		InxLogTypeEvtMain,					/**< Main system event log (not supported yet) */
		InxLogTypePrimary,					/**< History record of primary battery */
		InxLogTypeSecondary,				/**< History record of secondary battery */
		InxLogTypeDiagnosis,				/**< History record of diagnosis */
		InxLogTypeError,					/**< History record of error */
		InxLogTypeDaily						/**< History record of daily */
	} InxLogType;

	typedef enum {
		InxPowerDCInput = 0,				/**< DC Input */
		InxPowerPrimary,					/**< Primary Battery */
		InxPowerSecondary,					/**< Secondary Battery */
		InxPowerError,						/**< Power source Error */
	} InxPowerSource;

	typedef enum {
		InxImageAttributeOffset = (1UL << 0),		/**< enable to get offset image */
		InxImageAttributeOax = (1UL << 1),			/**< OAX or OBX  */
		InxImageAttributeFrame = (1UL << 2)			/**< can load from frame buffer  */
	} InxImageAttribute;

	typedef enum {
		InxExpCtrlOffset = (1UL << 0)					/**< offset on / off */
		, InxExpCtrlOffsetOax = (1UL << 1)				/**< OAX / OBX */
		, InxExpCtrlNoSave = (1UL << 2)					/**< Don't save image */		
		, InxExpCtrlClear = (1UL << 3)					/**< Do discharge before first acquisition */
		, InxExpCtrlClear2 = (1UL << 4)					/**< Do discharge before exposure (first RAW) */
		, InxExpCtrlDelayObx = (1UL << 5)				/**< Delay offset window to get OBX */
	} InxExpCtrl;

	typedef enum {
		InxImgOrientFree = 0			/**< Free */
		, InxImgOrientFront				/**< Front up */
		, InxImgOrientBack				/**< Back up*/
		, InxImgOrientTop				/**< Top up*/
		, InxImgOrientBottom			/**< Bottom up */
		, InxImgOrientLeft				/**< Left up */
		, InxImgOrientRight				/**< Right up */
	} InxImgOrient;

	typedef enum {
		InxImgExpTypeNone = 0		/**< not set */
		, InxImgExpTypeAcquire		/**< acquire directly */
		, InxImgExpTypeSync			/**< software sync. */
		, InxImgExpTypeAed			/**< AED */
	} InxImgExpType;

	typedef enum {
		InxImgErrRoic0 = (1UL << 0),			/**< Failure on checking ROIC 0 configuration */
		InxImgErrRoic1 = (1UL << 1),			/**< Failure on checking ROIC 1 configuration */
		InxImgErrRoic2 = (1UL << 2), 			/**< Failure on checking ROIC 2 configuration */
		InxImgErrRoic3 = (1UL << 3), 			/**< Failure on checking ROIC 3 configuration */
		InxImgErrRoic4 = (1UL << 4), 			/**< Failure on checking ROIC 4 configuration */
		InxImgErrRoic5 = (1UL << 5), 			/**< Failure on checking ROIC 5 configuration */
		InxImgErrRoic6 = (1UL << 6), 			/**< Failure on checking ROIC 6 configuration */
		InxImgErrRoic7 = (1UL << 7), 			/**< Failure on checking ROIC 7 configuration */
		InxImgErrRoic8 = (1UL << 8), 			/**< Failure on checking ROIC 8 configuration */
		InxImgErrRoic9 = (1UL << 9), 			/**< Failure on checking ROIC 9 configuration */
		InxImgErrRoic10 = (1UL << 10), 			/**< Failure on checking ROIC 10 configuration */
		InxImgErrRoic11 = (1UL << 11), 			/**< Failure on checking ROIC 11 configuration */
		InxImgErrRoic12 = (1UL << 12), 			/**< Failure on checking ROIC 12 configuration */
		InxImgErrRoic13 = (1UL << 13), 			/**< Failure on checking ROIC 13 configuration */
		InxImgErrRoic14 = (1UL << 14), 			/**< Failure on checking ROIC 14 configuration */
		InxImgErrRoic15 = (1UL << 15), 			/**< Failure on checking ROIC 15 configuration */
		InxImgErrRoic16 = (1UL << 16), 			/**< Failure on checking ROIC 16 configuration */
		InxImgErrRoic17 = (1UL << 17), 			/**< Failure on checking ROIC 17 configuration */
		InxImgErrGate = (1UL << 24),			/**< Failure on checking gate */
		InxImgErrInit = (1UL << 25), 			/**< ROIC initialization timed out */
		InxImgErrAed = (1UL << 26), 			/**< AED failed */
		InxImgErrDma = (1UL << 27), 			/**< DMA timed out */
		InxImgErrPower = (1UL << 28), 			/**< Power system failure */
		InxImgErrTimeout = (1UL << 29), 		/**< Image module timed out */
		InxImgErrPanel = (1UL << 30), 			/**< Panel configuration error */
		InxImgErrDriver = (1UL << 31), 			/**< Driver error */
	} InxImageErrorCode;

	typedef enum {
		InxInfoPowerDc			= (1UL << 0),			/**< Power source is DC input */
		InxInfoPowerPrimary		= (1UL << 1),			/**< Power source is primary battery */
		InxInfoPowerSecondary	= (1UL << 2), 			/**< Power source is secondary battery */
		InxInfoComSubsys		= (1UL << 3), 			/**< Communication to subsystem is okay */
		InxInfoUsePrimary		= (1UL << 4),			/**< can report primary battery information */
		InxInfoUseSecondary		= (1UL << 5),			/**< can report secondary battery information */
		InxInfoUseTp			= (1UL << 6),			/**< can report temperature data */
		InxInfoUseHumidity		= (1UL << 7),			/**< can report humidity data */
		InxInfoUseG				= (1UL << 8),			/**< can report G sensor data */
		InxInfoUsePressure		= (1UL << 9),			/**< can report air pressure data */
		InxInfoUseMotion		= (1UL << 10),			/**< can report angle data */
		InxInfoUseAngle			= (1UL << 11),			/**< can report angle data */
		InxInfoAlarmCharge		= (1UL << 24),			/**< alarm caused by charging battery */
		InxInfoErrorPanel		= (1UL << 25),			/**< error caused by panel defect detection (over specification) */
		InxInfoAlarmClibration	= (1UL << 26),			/**< Alarm caused by request of calibration */
		InxInfoAlarmErrCode		= (1UL << 27), 			/**< Alarm caused by image module (InxImageErrorCode) */
		InxInfoAlarmStorage		= (1UL << 28), 			/**< Alarm caused by storage failure */
		InxInfoAlarmEth			= (1UL << 29), 			/**< Alarm caused by Ethernet interface failure */
		InxInfoAlarmWifi		= (1UL << 30), 			/**< Alarm caused by wireless Interface failure */
		InxInfoAlarmSw			= (1UL << 31), 			/**< Alarm caused by software self diagnosis failure */
	} InxRuntimeInfo;

	typedef enum 
	{
		InxFpdSshModeConsole = (1UL << 0) ,			/**< enable console */
		InxFpdSshModeFile = (1UL << 1)	,			/**< enable file (SFTP) */
		InxFpdSshModeRoot = (1UL << 7)				/**< enable root (dangerous) */
	} InxFpdSshMode;

	// =================
	// Structure
	// =================
#pragma pack(push, 1)
	typedef struct InxFpdEthInfo_ {
		unsigned char ip4[4];                    /**< ipv4 address */
		unsigned char ip4prefix;                 /**< ipv4 prefix */
		unsigned char gateway4[4];               /**< ipv4 gateway address */
		unsigned char dhcp4;                     /**< InxFpdDhcp */
		unsigned char ip6[16];                   /**< ipv6 address */
		unsigned char ip6prefix;                 /**< ipv4 prefix */
		unsigned char gateway6[16];              /**< ipv6 gateway address */
		unsigned char dhcp6;                     /**< InxFpdDhcp */
	} InxFpdEthInfo;

	typedef struct InxFpdWifiInfo_ {
		InxFpdEthInfo    base;
		unsigned char mode;                                 /**< #InxWifiMode */
		unsigned char countryCode[2 + 1];                   /**< country code */
		unsigned short channel24;                           /**< 2.4GHz channel */
		unsigned short channel5;                            /**< 5GHz channel */
		unsigned char auth;                                 /**< InxAuth */
		char ssid[INX_SSID_LEN + 1];						/**< ssid */
		char passphrase[INX_PASSPHRASE_LEN + 1];			/**< passphrase */
	} InxFpdWifiInfo;

	typedef struct InxScanInfo_ {
		unsigned char bssid[6];			/**< BSSID */
		char ssid[33];					/**< string of SSID name, max length = 32, padded with '\0' */
		unsigned char channel;			/**< bound channel */
		unsigned char auth;				/**< authentication method, see #FpdWifiAuth */
		short signal;					/**< signal strength, -128 ~ 127 dBm */
	} InxScanInfo;

	typedef struct InxScanList_ {
		unsigned char num;				/**< number of records in list */
		InxScanInfo *list;				/**< information list */
	} InxScanList;

	typedef struct InxFpdSpec_ {
		char model[INX_MODEL_LEN + 1];	    /**< model name (ASCIIZ) */
		char serial[INX_SERIAL_LEN + 1];	/**< serial number (ASCIIZ) */
		unsigned char sysVer[2];                    /**< Main system version, byte0: major, byte1:minor*/
		unsigned char subVer[2];                    /**< Sub system version, byte0: major, byte1:minor */
		unsigned char fpgaVer[2];                   /**< FPGA bitstream version, byte0: major, byte1:minor */
	} InxFpdSpec;

	typedef struct InxKernelInfo_ {
		unsigned char kernelVer[2];					/**< Kernel version, byte0: major, byte1:minor */
		unsigned char osVer[2];						/**< Os version, byte0: major, byte1:minor */
		char buildInfo[25];							/**< Kernel build information (ASCIIZ) */
	} InxKernelInfo;

	typedef struct InxImageSpec_ {
		unsigned short imgWidth;
		unsigned short imgHeight;
		unsigned char numFrame;
	} InxImageSpec;

	/**< FPD operation status */
	typedef struct InxFpdOperStatus_ {
		unsigned char mode;							/**< Operation mode */
		unsigned char state;						/**< Busy/Idle */
		unsigned int fpdInfo;                       /**< FpdInfo */
		unsigned int errorCode;						/**< Error code */
		unsigned char selected;						/**< Controlled by the host 1(Yes)/0(No) */
		char hostId[25];                            /**< Host that selected the FPD */
	}InxFpdOperStatus;

	//-----------------------------------------------------------------------------
	typedef struct InxDiagBattInfo_ {
		unsigned char capacityP;			/**< battery remaining capacity: 1 % */
		char temperatureC;					/**< battery temperature: 1 degreeC */
		unsigned short voltageMv;			/**< charging/discharging voltage in mV */
		short currentMa;					/**< charging/discharging current in mA */
		unsigned short totalMah;			/**< full capacity (FFFFh if not available) */
		unsigned short cycle;				/**< cycle time (FFFFh if not available) */
		char device[20 + 1];				/**< device name */
	} InxDiagBattInfo;

	//-----------------------------------------------------------------------------
	typedef struct InxDiagTemperature_ {
		char cur;					/**< current temperature: 1 degreeC */
		char min;					/**< minimal temperature: 1 degreeC */
		char max;					/**< maximal temperature: 1 degreeC */
	} InxDiagTemperature;

	//-----------------------------------------------------------------------------
	typedef struct InxGsensorValue_ {
		unsigned char x;					/**< acceleration along x-axis: 1 G */
		unsigned char y;					/**< acceleration along y-axis: 1 G */
		unsigned char z;					/**< acceleration along z-axis: 1 G */
	} InxGsensorValue;

	typedef struct InxDiagGsensor_ {
		InxGsensorValue cur;		/**< current values */
		InxGsensorValue min;		/**< minimal values */
		InxGsensorValue max;		/**< maximal values */
	} InxDiagGsensor;

	//-----------------------------------------------------------------------------
	typedef struct InxDiagHumidity_ {
		unsigned char cur;					/**< current humidity: 1 % */
		unsigned char min;					/**< minimal humidity: 1 % */
		unsigned char max;					/**< maximal humidity: 1 % */
	} InxDiagHumidity;

	//-----------------------------------------------------------------------------
	typedef struct InxDiagPressure_ {
		unsigned short cur;				/**< current pressure: 1 hPa */
		unsigned short min;				/**< minimal pressure: 1 hPa */
		unsigned short max;				/**< maximal pressure: 1 hPa */
	} InxDiagPressure;

	//-----------------------------------------------------------------------------
	typedef struct InxMotionValue_ {
		short x;					/**< acceleration along x-axis: 1 mG */
		short y;					/**< acceleration along y-axis: 1 mG */
		short z;					/**< acceleration along z-axis: 1 mG */
	} InxMotionValue;

	//-----------------------------------------------------------------------------
	typedef struct InxDiagMotion_ {
		InxMotionValue cur;	/**< current values */
		InxMotionValue min;	/**< minimal values */
		InxMotionValue max;	/**< maximal values */
	} InxDiagMotion;

	//-----------------------------------------------------------------------------
	typedef struct InxAngleValue_ {
		short x;					/**< angular acceleration along x-axis: 1 dps */
		short y;					/**< angular acceleration along y-axis: 1 dps */
		short z;					/**< angular acceleration along z-axis: 1 dps */
	} InxAngleValue;

	//-----------------------------------------------------------------------------
	typedef struct InxDiagAngle_ {
		InxAngleValue cur;	/**< current values */
		InxAngleValue min;	/**< minimal values */
		InxAngleValue max;	/**< maximal values */
	} InxDiagAngle;

	typedef struct InxExposureInfo_ {
		unsigned char controlMode;
		unsigned short xrayWinMs;
		unsigned short offsetWinMs;
		unsigned char userKey[16];
	} InxExposureInfo;
	
	typedef struct InxFpdSysTime_ {
		unsigned short year;		/**< year from 1 */
		unsigned char month;		/**< month from 0 to 11 */
		unsigned char day;			/**< day from 1 to 31 */
		unsigned char hour;			/**< hour from 0 to 23 */
		unsigned char minute;		/**< minute from 0 to 59 */
		unsigned char second;		/**< second from 0 to 59 */
		unsigned char ms;			/**< in 10 ms */
		unsigned char weekDay;		/**< day of the week from 0 to 6 */
	} InxFpdSysTime;

	typedef struct InxFpdDev_ {
		char hostname[20 + 1];	/**< hostname (ASCIIZ) */
		char model[24 + 1];	    /**< model name (ASCIIZ) */
		char serial[24 + 1];	/**< serial number (ASCIIZ) */
		struct {
			unsigned char mac[6];			/**< MAC address */
			unsigned char ip4[4];			/**< IPv4 address */
			unsigned char ip6[16];			/**< IPv6 address */
		} eth;
		struct {
			unsigned char mac[6];			/**< MAC address */
			unsigned char ip4[4];			/**< IPv4 address */
			unsigned char ip6[16];			/**< IPv6 address */
			char ssid[32 + 1];				/**< default SSID if SoftAP enabled (ASCIIZ) */
		} wifi;
	} InxFpdDev;

	typedef struct InxImgKey_ {
		unsigned char  imageKey[INX_IMGKEY_LEN];    /**< Image key */
		unsigned char  userKey[INX_MAX_USER_KEY];   /**< User specified data */
	} InxImgKey;

	typedef struct InxImgInfo_ {
		unsigned char attribute;			 /**< attribute refers to #FpdImgAttr  */
		InxFpdSysTime time;					 /**< elapsed seconds since 2000/01/01 0:00:00 */
		unsigned short xrayWinMs;            /**< #IdaXrayWin */
		unsigned short offsetWinMs;          /**< #IdaXrayWin */
		unsigned char orientation;           /**< #IdaOrient */
		InxImgKey key;                       /**< key */
	} InxImgInfo;

	typedef struct InxImgList_ {
		unsigned short num;                 /**< Number of image */
		InxImgInfo *images;					/**< Flexible array member */
	} InxImgList;

	//-----------------------------------------------------------------------------
	typedef struct IdaCalibInfo_ {
		InxFpdSysTime stamp;					/**< Timestamp set by host */
		unsigned int totalSize;				/**< file size, set to 0 if not used */
		unsigned char check[16];			/**< Check information set by host to verify or identify file */
	} IdaCalibInfo;

	typedef struct InxCalibList_ {
		unsigned char num;						/**< number of calibration data items for each type */
		unsigned char lastDefect;				/**< index of last written defect data */
		unsigned char lastGain;					/**< index of last written gain data */
		unsigned char lastOffset;				/**< index of last written offset data */
		IdaCalibInfo *list;						/**< The list of calibration data information, in order of defect, gain, and offset */
	} InxCalibList;

	typedef struct InxTransferReply_ {
		unsigned short reqId;            /**< Request Id of the image */
		unsigned char  type;			 /**< Type depends on type of transfer */
		unsigned int   size;             /**< size of image */
	} InxTransferReply;

	typedef struct InxImageFormat_{
		unsigned char	type;				/**< Image type */
		unsigned int	time;				/**< Elapsed seconds from 2000/01/01 0:00:00 */
		unsigned short	width;				/**< Image width */
		unsigned short	height;				/**< Image height */
		unsigned char	imageKey[10];		/**< Image key */
		unsigned char	userKey[16];		/**< User specified key */
		unsigned char	serialNumber[25];	/**< Serial number */
		unsigned char	modelName[25];		/**< Model name */
		unsigned short	xrayWinMs;          /**< X-ray window */
		unsigned short	offsetWinMs;        /**< Offset window */
		unsigned char	orientation;		/**< Orientation type */
		unsigned int	imageErrorCode;		/**< Image module error code */
		unsigned char	acquireMode;		/**< Acquisition method */		
		unsigned short	exposureLine1;       /**< AED exposure line 1 */
		unsigned short	exposureLine2;       /**< AED exposure line 2 */
		unsigned int	rawImageSize;		/**< Raw image size */
	} InxImageFormat;

	typedef struct InxFpdOrient_
	{
		short roll;            /**< roll 0.1 degree */
		short pitch;			/**< pitch 0.1 degree */
		short yaw;				/**< yaw 0.1 degree */
	} InxFpdOrient;

	typedef struct InxFpdPosition_
	{
		short offsetX;			/**< offset along x-axis (1mm) */
		short offsetY;			/**< offset along y-axis (1mm) */
		short offsetZ;			/**< offset along z-axis (1mm) */
	} InxFpdPosition;

	typedef struct InxTpAlarm_
	{
		char tpHigh;				/**< High temperature alarm point */
		char tpShutdown;			/**< High temperature alarm to shutdown system */
		char tpLow;					/**< Low temperature alarm point */
	} InxTpAlarm;

	typedef struct InxHwCondition_
	{
		unsigned short	ioState;				/**< Pin status depends on model definition */
		unsigned char	ioCount[INX_HW_IO];		/**< trigger counter */
		short volt[INX_HW_VOLTAGE];				/**< list of monitoring voltage values depends on model definition */
	} InxHwCondition;

	typedef struct InxFpdMeterAccRaw_
	{
		short x;					/**< raw acceleration data along the x-axis: 1/8192 mG */
		short y;					/**< raw acceleration data along the y-axis: 1/8192 mG */
		short z;					/**< raw acceleration data along the z-axis: 1/8192 mG */
	} InxFpdMeterAccRaw;

	typedef struct InxFpdMeterAccCalib_
	{
		short a;					/**< scalar constant of the x axis */
		short b;					/**< scalar constant of the y axis */
		short c;					/**< scalar constant of the z axis */
		short x0;					/**< bias constant of the x axis */
		short y0;					/**< bias constant of the y axis */
		short z0;					/**< bias constant of the z axis */
	} InxFpdMeterAccCalib;

	typedef struct InxFpdMeterGyroRaw_ 
	{
		short x;					/**< raw angular rate along the x-axis: 1/32 dps */
		short y;					/**< raw angular rate along the y-axis: 1/32 dps */
		short z;					/**< raw angular rate along the z-axis: 1/32 dps */
	} InxFpdMeterGyroRaw;

	typedef struct InxFpdMeterGyroCalib_ 
	{
		short a;					/**< scalar constant of the x axis */
		short b;					/**< scalar constant of the y axis */
		short c;					/**< scalar constant of the z axis */
		short x0;					/**< bias constant of the x axis */
		short y0;					/**< bias constant of the y axis */
		short z0;					/**< bias constant of the z axis */
	} InxFpdMeterGyroCalib;

	typedef struct InxFpdMeterMagnetRaw_
	{
		short x;					/**< raw magnetic magnitude along the x-axis: 1/4096 mGauss */
		short y;					/**< raw magnetic magnitude along the y-axis: 1/4096 mGauss */
		short z;					/**< raw magnetic magnitude along the z-axis: 1/4096 mGauss */
	} InxFpdMeterMagnetRaw;

	typedef struct InxFpdMeterMagnetCalib_
	{
		short a;          /**< scalar constant of the x axis */
		short b;          /**< scalar constant of the y axis */
		short c;          /**< scalar constant of the z axis */
		short x0;         /**< bias constant of the x axis */
		short y0;         /**< bias constant of the y axis */
		short z0;         /**< bias constant of the z axis */
	} InxFpdMeterMagnetCalib;

	typedef struct InxExpCfg_ {
		char           type;                        /**< IdaExp */
		char           ofstType;                    /**< IdaOfst */
		unsigned short xrayWinMs;                   /**< X-ray window */
		unsigned short offsetWinMs;                 /**< Offset window */
		unsigned char  num;                         /**< Number of image */
		InxImgKey key;
	} InxExpCfg;

	typedef struct InxFmtImgNotify_ {
		unsigned char offset;
		unsigned char num;
		InxImgKey key;
	} InxFmtImgNotify;

	typedef struct InxCalibrationSpec_ {
		unsigned short darkRatioLow;		/**< ratio to calculate lower bound of dark mean */
		unsigned short darkRatioHigh;		/**< ratio to calculate upper bound of dark mean */
		unsigned short lightRatioLow;		/**< ratio to calculate lower bound of light mean */
		unsigned short lightRatioHigh;		/**< ratio to calculate upper bound of light mean */
		unsigned short correctRatioLow;	/**< ratio to calculate lower bound of correct mean */
		unsigned short correctRatioHigh;	/**< ratio to calculate upper bound of correct mean */
		unsigned short darkRatio1;			/**< ratio of loop 1 of dark defect, unit 0.1 */
		unsigned short darkRatioN;			/**< ratio of other loops of dark defect, unit 0.1 */
		unsigned short lightRatio1;		/**< ratio of loop 1 of light defect, unit 0.1 */
		unsigned short lightRatioN;		/**< ratio of other loops of light defect, unit 0.1 */
		unsigned short correctRatio1;		/**< ratio of loop 1 of correct defect, unit 0.1 */
		unsigned short correctRatioN;		/**< ratio of other loops of correct defect, unit 0.1 */
		unsigned short darkCvLowBound;		/**< lower boundary of coefficient of variation (CV) of dark defect, unit 0.01% */
		unsigned short darkCvHighBound;	/**< upper boundary of coefficient of variation (CV) of dark defect, unit 0.01% */
		unsigned short lightCvLowBound;	/**< lower boundary of coefficient of variation (CV) of light defect, unit 0.01% */
		unsigned short lightCvHighBound;	/**< upper boundary of coefficient of variation (CV) of light defect, unit 0.01% */
		unsigned short correctCvLowBound;	/**< lower boundary of coefficient of variation (CV) of correct defect, unit 0.01% */
		unsigned short correctCvHighBound;	/**< upper boundary of coefficient of variation (CV) of correct defect, unit 0.01% */
	} InxCalibrationSpec;

#pragma pack(pop)
	
	//=============================================================================
	/** Expsosure mode
	/** One-to-one mapping of api header
	*/
	typedef enum {
		InxExpModeAedOneShot = 0x1            /**< AED one shot mode */
		, InxExpModeAedRepeat                 /**< Continuous AED mode */
		, InxExpModeAcquisition
		, InxExpModeDischarge
		, InxExpModeReset
		, InxExpModeSwSync
	} InxExpMode;

	typedef enum {
		IdaXWin200ms = 200
		, IdaXWin500ms = 500
		, IdaXWin1s = 1000
		, IdaIMXWin3s = 3000
	} IdaXrayWin;
	   
	//=============================================================================
	/** Detector setting type
	*/
	typedef enum {
		IdaSettingFpga = 1  /**< FPGA settings */
		, IdaSettingEth     /**< Ethernet settings */
		, IdaSettingWifi    /**< Wireles settings */
	} IdaSetting;

	//=============================================================================
	/** Notification code
	*/
	typedef enum {
		InxNotifyDrop = 1,              /**< data: [U8]G-value of shock event */
		InxNotifyTpHigh,				/**< High temperature event. data [S8] temperature */
		InxNotifyPriBattLow,            /**< Primary battery low event. data [U8] capacity */
		InxNotifyPriBattTpHigh,			/**< Primary battery high temerpature event. no data */
		InxNotifySecBattLow,            /**< Secondary battery low event. data [U8] capacity */
		InxNotifySecBattTpHigh,			/**< Second battery high temperature event. no data */
		InxNotifyRtcChange,             /**< RTC modified event. data is rtc value */
		InxNotifyTpHighRecover,			/**< High temperature event. data [S8] temperature */
		InxNotifyTpLow,					/**< Low temperature event. data [S8] temperature */
		InxNotifyTpLowRecover,			/**< Low temperature event. data [S8] temperature */
		InxNotifyImgReady,              /**< Image ready notification, data[9:0] contains image key */
		InxNotifyImgErrCode,			/**< Error code was generated due to operation */
		InxNotifyTpShutdown,			/**< Internal temperature is over the shutdown temperature */
		InxNotifyTpFail,				/**< Internal temperature sensors failed simultaneously */
		InxNotifyLeaveEmerg,			/**< Left emergency mode */
		InxNotifyImgExposure,			/**< Start exposure */
		InxNotifyAEDRawImgReady,		/**< AED Raw Image ready notification */
		InxNotifyAEDReadyExposure		/**< AED Ready for exposure */
	} InxNotfiyType;

	//-----------------------------------------------------------------------------

	/**
	* @brief    Notification callback
	*
	*
	* @param    dIdx            The detector index
	* @param    nType           Type of notification
	* @param	time			The time at which the notification is generated
	* @param    param           data of notification, allocated by runtime if not integral type
	*/
	typedef void(__cdecl *InxNotifyCallback)(int dIdx, int nType, InxFpdSysTime *time, void* param);

	/**
	* @brief    Operation callback
	*
	*
	* @param    dIdx            The detector index
	* @param    opType          Type of operation
	* @param    result          Result of operation
	* @param    param1          data of operation outcome
	* @param    param2          data of operation outcome, allocated by runtime if not integral type
	*/
	typedef void(__cdecl *InxEventCallback)(int dIdx, int opType, int result, void* param1, void* param2);

	/**
	* @brief    Get API version
	* @param    major			Major version number
	* @param    minor			Minor version number
	* @param    revison			Revison version number
	* @param    result          Result of operation
	*/
	INX_API InxResult __cdecl InxGetApiVersion(unsigned char* major, unsigned char* minor, unsigned char* revison);


	/**
	* @brief    Free memory allocated by runtime
	* @memPtr	Pointer to memory to be released
	* @return   None
	*/

	// FPD_API void __cdecl Ida_FreeMemory(void* memPtr);

	/**
	* @brief    Initialize runtime
	* @param    notifyCb	Notification callback
	* @param	eventCb		Event callback
	* @return   The result of runtime initialization
	*/
	INX_API InxResult __cdecl InxInitializeRuntime(InxNotifyCallback notifyCb, InxEventCallback eventCb);

	/**
	* @brief    Terminate runtime
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdTermRuntime argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      0
	* opType    IdaEventIdTermRuntime
	* result    result of terminate runtime
	* param1    NULL
	* param2    NULL
	*
	* @return   IdaResult
	*/
	INX_API InxResult __cdecl InxTerminateRuntime(void);

	/**
	* @brief    Read connect setting
	*
	* The function returns immediately
	*
	* @param    aliveTime            Client connect alive time if connected (in seconds) 
	* @param    requestTime          Time to wait for reply of REQUEST message (in seconds)
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxReadConnectSetting(unsigned short *aliveTime, unsigned char *requestTime);

	/**
	* @brief    Write connect setting
	*
	* The function returns immediately
	* , this function need to execute before InxConnectFpd
	*
	* @param    aliveTime            Client connect alive time if connected (in seconds)
	* @param    requestTime          Time to wait for reply of REQUEST message (in seconds)
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxWriteConnectSetting(unsigned short aliveTime, unsigned char requestTime);

	/**
	* @brief    Read connect reach setting
	*
	* The function returns immediately
	*
	* @param    connectTime         Interval to send out CONNECT message (in seconds)
	* @param    connectTry          NotReachable will be alerted if still can't get connection over times
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxReadConnectReachSetting(unsigned char *connectTime, unsigned char *connectTry);

	/**
	* @brief    Write connect reach setting
	*
	* The function returns immediately
	* , this function need to execute before InxConnectFpd
	*
	* @param    connectTime         Interval to send out CONNECT message (in seconds)
	* @param    connectTry          NotReachable will be alerted if still can't get connection over times
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxWriteConnectReachSetting(unsigned char connectTime, unsigned char connectTry);

	/**
	* @brief    Read connect bulk Sync setting
	*
	* The function returns immediately
	*
	* @param    bulkSync			Try to do sync for each specific times of bulk transmission
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxReadConnectBulkSync(unsigned short *bulkSync);

	/**
	* @brief    Write connect bulk Sync setting
	*
	* The function returns immediately
	* , this function need to execute before InxConnectFpd
	*
	* @param    bulkSync			Try to do sync for each specific times of bulk transmission
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxWriteConnectBulkSync(unsigned short bulkSync);

	/**
	* @brief    Discover all/specified Detector in the network infrastructure
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdDiscover argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    IdaEventIdDiscover
	* result    result of discover
	* param1    number of discovered Detector
	* param2    Pointer to list of fpd
	*
	* @param    discoverAll     Discover all reachable Detector (1: Yes, 0: No)
	* @param    mask		    Mask of serial number, ignored if discoverAll set to 0
	* @param    replyTime       Time of invoking callback after the function has been called (seconds)
	* @return   The result of scheduling operation
	*
	*/
	INX_API InxResult __cdecl InxDiscoverFpd(char discoverAll, const char *mask, const unsigned int replyTime);


	/**
	* @brief   Connect to specified Detector and attached it to detector runtime manager
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdEventConnect argument is invoked.
	* The detector index is passed as argument of InxEventCallback
	* If the result is IdaResultTimedout, the dIdx is no longer valid
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    IdaEventIdConnect
	* result    result of connect
	* param1    Index of FPD that is connected
	* param2    NULL
	*
	* @param    serial	The idx of specified Detector
	* @param	prefer	The preference of connection
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxConnectFpd(const char *serial, unsigned char prefer);

	/**
	* @brief    Disconnect from specified session
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdDisconnect argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      0
	* opType    IdaEventIdDisconnect
	* result    result of disconnect
	* param1    Index of FPD that has been disconnected
	* param2    0
	*
	* @param    dIdx            The detector index
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxDisconnectFpd(int dIdx);


	/**
	* @brief    Configure ethernet settings
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdSetEthCfg argument is invoked.
	* The dhcp4 of the setting is only can set InxFpdDhcpDisable or InxFpdDhcpClient.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    IdaEventIdSetEthCfg
	* result    result of config ethernet
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx         The detector index
	* @param    setting      Setting to be applied
	* @return   if > 0, the specific id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxSetFpdEthConfig(int dIdx, InxFpdEthInfo *setting);

	/**
	* @brief    Retrieve ethernet settings
	*
	* The function retrieve ethernet settings from specific FPD
	*
	* @param    dIdx         The detector index
	* @param    setting      Setting to be applied
	* @return   IdaResult
	*/
	INX_API int __cdecl InxGetFpdEthConfig(int dIdx, InxFpdEthInfo *setting);

	/**
	* @brief    Configure wireless settings
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdSetWifiCfg argument is invoked.
	* The dhcp4 of the setting in AP mode is only can set InxFpdDhcpDisable or InxFpdDhcpServer.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    IdaEventIdSetWifiCfg
	* result    result of config ethernet
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx         The detector index
	* @param    setting      Setting to be applied
	* @return   if > 0, the specific id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxSetFpdWifiConfig(int dIdx, InxFpdWifiInfo *setting);

	/**
	* @brief    Retrieve wireless settings
	*
	* The function retrieve wireless settings from specific FPD
	*
	* @param    dIdx         The detector index
	* @param    setting      Setting to be applied
	* @return   IdaResult
	*/
	INX_API int __cdecl InxGetFpdWifiConfig(int dIdx, InxFpdWifiInfo *setting);

	/**
	* @brief    Enter operation mode (Select the FPD)
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdEnterExpOper argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    IdaEventIdEnterExpOper
	* result    result of entering operation mode
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx         The detector index
	* @return   if > 0, the specific id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API InxResult __cdecl InxOpEnterOperationMode(int dIdx);

	/**
	* @brief    Exit operation mode (Deselect the FPD)
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdExitExpOper argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    IdaEventIdExitExpOper
	* result    result of exiting operation mode
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx         The detector index
	* @return   if > 0, the specific id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API InxResult __cdecl InxOpExitOperationMode(int dIdx);

	/**
	* @brief    Cancel current operation (Cancel the current operation and return to select mode )
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdCancelOper argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdCancelOper
	* result    result of cancelling current operation mode
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx         The detector index
	* @return   if > 0, the specific id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API InxResult __cdecl InxOpCancelOperation(int dIdx);

	/**
	* @brief    Make the specified Detector  ready for AED One shot exposure
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdStartExpAedOne argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdStartExpAedOne
	* result    result of Start AED one mode
	* param1    InxExpCfg
	* param2    NULL
	*
	* Detector is ready for exposure, the InxNotifyCallback is invoked
	* [InxNotifyCallback parameter]
	* dIdx      detector index
	* nType     InxNotifyImgExposure
	* param     NULL
	*
	* After each exposure, the InxNotifyCallback is invoked
	* [InxNotifyCallback parameter]
	* dIdx      detector index
	* nType     InxNotifyImgReady
	* param     InxFmtImgNotify
	*
	* @param    dIdx            The detector index
	* @param    exposureInfo    Exposure setting
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxOpAedOneShot(int dIdx, InxExposureInfo *exposureInfo);


	/**
	* @brief    Make the specified Detector ready for Software Sync exposure
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdExpSwSyncStart type argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdExpSwSyncStart
	* result    result of Start software sync mode
	* param1    NULL
	* param2    NULL
	*
	* After each exposure, the IdaNotifyCallback is invoked
	* [IdaNotifyCallback parameter]
	* dIdx      detector index
	* nType     IdaNotifyImgReady
	* param     IdaFmtImgNotify
	*
	* @param    dIdx            The detector index
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxOpSwSyncStart(int dIdx);

	/**
	* @brief    Make the specified Detector prepare for Software Sync exposure
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdExpSwSyncPrepare type argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdExpSwSyncPrepare
	* result    result of software sync preparation
	* param1    InxExpCfg
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param    exposureInfo    Exposure setting
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxOpSwSyncPrepare(int dIdx, InxExposureInfo *exposureInfo);

	/**
	* @brief    Make the specified Detector prepare for Software Sync exposure
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdExpSwSyncPrepare type argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdExpSwSyncPrepare
	* result    result of software sync preparation
	* param1    InxExpCfg
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param    exposureInfo    Exposure setting
	* @param    num				Number of generated image
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxOpSwSyncPrepareMulti(int dIdx, InxExposureInfo *exposureInfo, unsigned short num);

	/**
	* @brief    Make the specified Detector do Software Sync exposure
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdExpSwSyncExposure type argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdExpSwSyncExposure
	* result    result of software sync exposure
	* param1    NULL
	* param2    NULL
	*
	* Detector is ready for exposure, the InxNotifyCallback is invoked
	* [InxNotifyCallback parameter]
	* dIdx      detector index
	* nType     InxNotifyImgExposure
	* param     NULL
	*
	* After each exposure, the InxNotifyCallback is invoked
	* [InxNotifyCallback parameter]
	* dIdx      detector index
	* nType     InxNotifyImgReady
	* param     InxFmtImgNotify
	*
	* @param    dIdx            The detector index
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxOpSwSyncExposure(int dIdx);

	/**
	* @brief    Make detector reset the exposure mode
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdReset argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdReset
	* result    result of reset operation mode
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxOpReset(int dIdx);

	/**
	* @brief    Reboot detector
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdReboot argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdBoot
	* result    result of reboot detector
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxSysReboot(int dIdx);

	/**
	* @brief    Take image from detector by software command
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdTakeExpManual argument is invoked.
	*
	* The function send a image acquisition command to detector.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdTakeExpManual
	* result    result of Take manual exposure
	* param1    InxExpCfg
	* param2    NULL
	*
	* Detector is ready for exposure, the InxNotifyCallback is invoked
	* [InxNotifyCallback parameter]
	* dIdx      detector index
	* nType     InxNotifyImgExposure
	* param     NULL
	*
	* After each exposure, the InxNotifyCallback is invoked
	* [InxNotifyCallback parameter]
	* dIdx      detector index
	* nType     InxNotifyImgReady
	* param     InxFmtImgNotify
	*
	* @param    dIdx            The detector index
	* @param    exposureInfo    Exposure setting
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxOpImageAcquisition(int dIdx, InxExposureInfo *exposureInfo);

	/**
	* @brief    Make the specified Detector  ready for AED Continuous shot exposure
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdStartExpAed argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdStartExpAedRepeat
	* result    result of Start AED mode
	* param1    NULL
	* param2    NULL
	*
	* Detector is ready for exposure, the InxNotifyCallback is invoked
	* [InxNotifyCallback parameter]
	* dIdx      detector index
	* nType     InxNotifyImgExposure
	* param     NULL
	*
	* After each exposure, the InxNotifyCallback is invoked
	* [InxNotifyCallback parameter]
	* dIdx      detector index
	* nType     InxNotifyImgReady
	* param     InxFmtImgNotify
	*
	* @param    dIdx            The detector index
	* @param    exposureInfo    Exposure setting
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxOpAedRepeat(int dIdx, InxExposureInfo *exposureInfo);	

	/**
	* @brief    Discharge the panel of Detector
	*
	* The function returns immediately after issuing discharge operation
	* , but the operation is not completed until
	* the InxEventCallback with discharge type argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdDischarge
	* result    result of discharge Detector
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param	num				Number of discharges to be performed
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxOpDischarge(int dIdx, unsigned char num);

	/**
	* @brief    TransferImage Image file
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with get Detector image argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    IdaEventIdTransferImage
	* result    result of TransferImage
	* param1    InxTransferReply
	* param2    Pointer to the address of image data
	*
	* @param    dIdx            The detector index
	* @param    key				Key of image to retrieve
	* @param    type			InxImgType
	* @param    fileNmae        Optional file name of image. Using InxKey if not specified
	* @return   The result of bulk sequence ID
	*/
	INX_API InxResult __cdecl InxOpGetFpdImageToFile(int dIdx, InxImgKey *key, unsigned char type, const char *fileName);

	/**
	* @brief    TransferImage Image file
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with get Detector image argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    IdaEventIdTransferImage
	* result    result of TransferImage
	* param1    InxTransferReply
	* param2    Pointer to the address of image data
	*
	* @param    dIdx            The detector index
	* @param    key				Key of image to retrieve
	* @param    type			InxImgType
	* @param    fileNmae        Optional file name of image. Using InxKey if not specified
	* @param    bulkSize        Bulk Size
	* @return   The result of bulk sequence ID
	*/
	INX_API InxResult __cdecl InxOpGetFpdImageToFile2(int dIdx, InxImgKey *key, unsigned char type, const char *fileName, unsigned short bulkSize);

	/**
	* @brief    TransferImage Image file
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with get Detector image argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    IdaEventIdTransferImage
	* result    result of TransferImage
	* param1    InxTransferReply
	* param2    Pointer to the address of image data
	*
	* @param    dIdx            The detector index
	* @param    key				Key of image to retrieve
	* @param    type			InxImgType
	* @param    bulkSize        Bulk Size
	* @return   The result of bulk sequence ID
	*/
	INX_API InxResult __cdecl InxOpGetFpdImage(int dIdx, InxImgKey *key, unsigned char type);

	/**
	* @brief    TransferImage Image file
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with get Detector image argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    IdaEventIdTransferImage
	* result    result of TransferImage
	* param1    InxTransferReply
	* param2    Pointer to the address of image data
	*
	* @param    dIdx            The detector index
	* @param    key				Key of image to retrieve
	* @param    type			InxImgType
	* @return   The result of bulk sequence ID
	*/
	INX_API InxResult __cdecl InxOpGetFpdImage2(int dIdx, InxImgKey *key, unsigned char type, unsigned short bulkSize);

	/**
	* @brief    Cancel the Bulk Transmition
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with the cancelled bulk transmition command argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    The cancelled bulk transmition command type
	* result    InxResultTimedOut
	* param1    InxTransferReply
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param    seqId			The bulk sequence ID
	* @return   The result of bulk sequence ID
	*/
	INX_API InxResult __cdecl InxSetBulkCancel(int dIdx, unsigned short seqId);

	/**
	* @brief    Retrieve PC generated calibration data from Detector
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with get Detector image argument is invoked.
	* If a customized calibration file is stored in FPD, the maximum size is 128MB
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdGetCalibData
	* result    result of get calibration data
	* param1    TBD
	* param2    Pointer to the address of image data
	*
	* @param    dIdx            The detector index
	* @param    cIdx            The calibration set index
	* @param    cType           Calibration data type (only InxImgTypeOffset16, InxImgTypeGain32 and InxImgTypeDefect8 are valid)
	* @param    fileName        File name of saved calibration data
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxReceiveCalibrationMap(int dIdx, char cIdx, char cType, const char *fileName);

	/**
	* @brief    Retrieve PC generated calibration data from Detector
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with get Detector image argument is invoked.
	* If a customized calibration file is stored in FPD, the maximum size is 128MB
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdGetCalibData
	* result    result of get calibration data
	* param1    TBD
	* param2    Pointer to the address of image data
	*
	* @param    dIdx            The detector index
	* @param    cIdx            The calibration set index
	* @param    cType           Calibration data type (only InxImgTypeOffset16, InxImgTypeGain32 and InxImgTypeDefect8 are valid)
	* @param    fileName        File name of saved calibration data
	* @param    bulkSize        Bulk Size
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxReceiveCalibrationMap2(int dIdx, char cIdx, char cType, const char * fileName, unsigned short bulkSize);

	/**
	* @brief    Send PC generated calibration data to Detector
	*
	* The function returns immediately after issuing get Detector image operation
	* , but the operation is not completed until
	* the InxEventCallback with get Detector image argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdSetCalibData
	* result    result of sending calibration data
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param    cIdx            The calibration set index
	* @param    cType           Calibration data type (only InxImgTypeOffset16, InxImgTypeGain32 and InxImgTypeDefect8 are valid)
	* @param    fileName        file name of image to send,
	* @param	check			Check information set by host to verify or identify file
	* @param	checkLen		Length of check in bytes. Max: 16
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxSendCalibrationMap(int dIdx, char cIdx, char cType, const char *fileName, unsigned char *check, int checkLen);

	/**
	* @brief    Send PC generated calibration data to Detector
	*
	* The function returns immediately after issuing get Detector image operation
	* , but the operation is not completed until
	* the InxEventCallback with get Detector image argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdSetCalibData
	* result    result of sending calibration data
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @param    cIdx            The calibration set index
	* @param    cType           Calibration data type (only InxImgTypeOffset16, InxImgTypeGain32 and InxImgTypeDefect8 are valid)
	* @param    fileName        file name of image to send,
	* @param	check			Check information set by host to verify or identify file
	* @param	checkLen		Length of check in bytes. Max: 16
	* @param    bulkSize        Bulk Size
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxSendCalibrationMap2(int dIdx, char cIdx, char cType, const char * fileName, unsigned char *check, int checkLen, unsigned short bulkSize);

	/**
	* @brief    Get Current State of Detector
	*
	* The function returns immediately with current State of Detector.
	*
	* @param    dIdx            The detector index
	* @param    status          Current State of Detector
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxGetFpdStatus(int dIdx, InxFpdOperStatus *status);

	/**
	* @brief    Get FPD information
	* The function returns immediately with run-time cached FPD information.
	*
	* @param    dIdx            The detector index
	* @param    fpdSpec         struct to retrieve FPD specification
	* @return   IdaResult
	*/
	INX_API int __cdecl InxGetFpdSpec(int dIdx, InxFpdSpec *fpdSpec);

	/**
	* @brief    Get FPD kernel information
	* The function returns immediately with run-time cached FPD kernel information.
	*
	* @param    dIdx            The detector index
	* @param    kernelInfo      Struct to retrieve FPD kernelInfo information
	* @return   IdaResult
	*/
	INX_API int __cdecl InxGetFpdKernelInfo(int dIdx, InxKernelInfo *kernelInfo);

	/**
	* @brief    Get Image specification
	* The function returns immediately with run-time cached FPD Image specification.
	*
	* @param    dIdx            The detector index
	* @param    InxImageSpec         struct to retrieve Image specification
	* @return   IdaResult
	*/
	INX_API int __cdecl InxGetImageSpec(int dIdx, InxImageSpec *imgSpec);

	/**
	* @brief    Get FPD communication status with sub system
	* The function returns immediately with run-time cached FPD information
	*
	*
	* @param    dIdx            The detector index
	* @param    communication	The communication status with sub system
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxGetFpdSubSysCommunication(int dIdx, unsigned short *communication);

	/**
	* @brief    Get FPD power source
	* The function returns immediately with run-time cached FPD information
	*
	*
	* @param    dIdx            The detector index
	* @param    powerType		The type of power source
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxGetFpdPowerSource(int dIdx, unsigned short *powerType);

	/**
	* @brief    Get Primary Battery Info
	* The function returns immediately with run-time cached diagnostic information
	*
	*
	* @param    dIdx            The detector index
	* @param    batteryInfo		Struct to retrieve Battery info
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxGetDiagPrimaryBattery(int dIdx, InxDiagBattInfo *batteryInfo);

	/**
	* @brief    Get Secondary Battery Info
	* The function returns immediately with run-time cached diagnostic information
	*
	*
	* @param    dIdx            The detector index
	* @param    batteryInfo		Struct to retrieve Battery info
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxGetDiagSecondaryBattery(int dIdx, InxDiagBattInfo *batteryInfo);

	/**
	* @brief    Get Temperature Info
	* The function returns immediately with run-time cached diagnostic information
	*
	*
	* @param    dIdx            The detector index
	* @param    temperatureInfo	Struct to retrieve Temperature info
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxGetDiagTemperature(int dIdx, InxDiagTemperature *temperatureInfo);

	/**
	* @brief    Get Sensor Info
	* The function returns immediately with run-time cached diagnostic information
	*
	*
	* @param    dIdx            The detector index
	* @param    sensorInfo		Struct to retrieve Sensor info
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxGetDiagGsensor(int dIdx, InxDiagGsensor *sensorInfo);

	/**
	* @brief    Get Humidity Info
	* The function returns immediately with run-time cached diagnostic information
	*
	*
	* @param    dIdx            The detector index
	* @param    humidityInfo	Struct to retrieve Humidity info
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxGetDiagHumidity(int dIdx, InxDiagHumidity *humidityInfo);

	/**
	* @brief    Get Pressure Info
	* The function returns immediately with run-time cached diagnostic information
	*
	*
	* @param    dIdx            The detector index
	* @param    pressureInfo	Struct to retrieve Pressure info
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxGetDiagPressure(int dIdx, InxDiagPressure *pressureInfo);

	/**
	* @brief    Get Motion Info
	* The function returns immediately with run-time cached diagnostic information
	*
	*
	* @param    dIdx            The detector index
	* @param    motionInfo	Struct to retrieve Motion info
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxGetDiagMotion(int dIdx, InxDiagMotion *motionInfo);

	/**
	* @brief    Get Angle Info
	* The function returns immediately with run-time cached diagnostic information
	*
	*
	* @param    dIdx            The detector index
	* @param    angleInfo		Struct to retrieve Angle info
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxGetDiagAngle(int dIdx, InxDiagAngle *angleInfo);

	/**
	* @brief    Get time of FPD
	* The function retrieve FPD information from run-time cache
	*
	* @param    dIdx            The detector index
	* @param    time            System time
	* @return   IdaResult
	*/
	INX_API int __cdecl InxGetFpdTime(int dIdx, InxFpdSysTime *time);

	/**
	* @brief    Set realtime clock of FPD
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdSetRtc argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    IdaEventIdSetRtc
	* result    result of set detector time
	* param1    command id
	* param2    pointer to U32 (seconds from 2000/1/1 0:00:00)
	*
	* @param    dIdx            The detector index
	* @param    time            seconds from 2000/1/1 0:00:00
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
	*/
	INX_API int __cdecl InxSetFpdTime(int dIdx, InxFpdSysTime time);

	/**
	* @brief    Scan wifi access point
	*
	* The function returns immediately after Ida_ScanAccessPoint
	* , but the operation is not completed until
	* the InxEventCallback with scan argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdScanWifi
	* result    Result of scan access point
	* param1    InxTransferReply
	* param2    Pointer of InxScanList
	*
	* @param    dIdx            The detector index
	* @return   The result of scheduling operation
	*/	
	INX_API InxResult __cdecl InxGetScanAccessPointList(int dIdx);

	/**
	* @brief    Get image list of Detector
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdGetImageList argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdGetImageList
	* result    Result of get image list
	* param1    InxTransferReply
	* param2    pointer of InxImgList
	*
	* @param    dIdx            The detector index
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxOpGetImageList(int dIdx);

	/**
	* @brief    Get Calibration map list of Detector
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with IdaEventIdGetCalibList argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdGetCalibList
	* result    result of get Calibration list
	* param1    InxTransferReply
	* param2    InxCalibList
	*
	* @param    dIdx            The detector index
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxGetCalibrationMapList(int dIdx);

	/**
	* @brief    Get log file of Detector
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with get log file argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdGetLog
	* result    result of get log file
	* param1    InxTransferReply
	* param2    Pointer to address of log data
	*
	* @param    dIdx            The detector index
	* @param	type			#IdaLogType
	* @param	logFile			File name of saved logfile
	* @return   The result of scheduling get log file operation.
	*/
	INX_API InxResult __cdecl InxGetLogFile(int dIdx, unsigned char type, const char *logFile);

	/**
	* @brief    Transfer time struct to the seconds
	*
	* @param    time            input time struct
	* @param	timeSecond		output second since 2000/01/01 0:00:00
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxUtilityTimeStruct2Second(InxFpdSysTime time, unsigned int *timeSecond);

	/**
	* @brief    Transfer the seconds to time struct
	*
	* @param    time            input second since 2000/01/01 0:00:00
	* @param	timeSecond		output time struct
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxUtilitySecond2TimeStruct(unsigned int timeSecond, InxFpdSysTime *time);

	/**
	* @brief    Parse the image information
	*
	* @param    imageData           Input image data.
	* @param	imageDataSize		Input Image data size.
	* @param	imgInfo				Output image information.
	* @return   Result of operation.
	*/
	INX_API int __cdecl InxUtilityParseImageData(unsigned char *imageData, unsigned int *imageDataSize, InxImageFormat *imgInfo);

	/**
	* @brief    Get fpd Apsignal
	*
	* @param    dIdx            The detector index
	* @param	apsignal		Fpd Apsignal
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxGetFpdApsignal(int dIdx, char *apsignal);

	/**
	* @brief    Get fpd orientation information
	*
	* @param    dIdx            The detector index
	* @param	orient			Fpd orientation information
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxGetFpdOrient(int dIdx, InxFpdOrient *orient);

	/**
	* @brief    Read fpd SSH information
	*
	* @param    dIdx					The detector index
	* @param	consoleService			Fpd console service enable (0 : Disable, 1: Enable)
	* @param	sftpService				Fpd sftp service enable (0 : Disable, 1: Enable)
	* @param	port					Fpd ssh port
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxReadFpdSshInfo(int dIdx, unsigned char *consoleService, unsigned char *sftpService, unsigned short *port);

	/**
	* @brief    Write fpd SSH information
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdSSHInfo argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdSSHInfo
	* result    result of write fpd SSH information
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx					The detector index
	* @param	consoleService			Fpd console service enable (0 : Disable, 1: Enable)
	* @param	sftpService				Fpd sftp service enable (0 : Disable, 1: Enable)
	* @param	port					Fpd ssh port
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxWriteFpdSshInfo(int dIdx, unsigned char consoleService, unsigned char sftpService, unsigned short port);

	/**
	* @brief    Read fpd SSH root service
	*
	* @param    dIdx					The detector index
	* @param	rootService				Fpd root service enable (0 : Disable, 1: Enable)
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxReadFpdSshRootService(int dIdx, unsigned char *rootService);

	/**
	* @brief    Write fpd SSH root service
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdSSHInfo argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdSSHInfo
	* result    result of write fpd SSH root service
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx					The detector index
	* @param	rootService				Fpd root service enable (0 : Disable, 1: Enable)
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxWriteFpdSshRootService(int dIdx, unsigned char rootService);

	/**
	* @brief	Clear system event log
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdClearSystemLog argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdClearSystemLog
	* result    result of clear system event log
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @return   The result of clear system event log
	*/
	INX_API InxResult __cdecl InxSysClearEventLog(int dIdx);

	/**
	* @brief	Clear system history log
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdClearSystemLog argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdClearSystemLog
	* result    result of clear system history log
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @return   The result of clear system history log
	*/
	INX_API InxResult __cdecl InxSysClearHistoryLog(int dIdx);

	/**
	* @brief	Clear system image data
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdClearSImageData argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdClearSImageData
	* result    result of clear system image data
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @return   The result of clear system image data
	*/
	INX_API InxResult __cdecl InxSysClearImageData(int dIdx);

	/**
	* @brief	Clear system calibration data
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdClearCalibrationData argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdClearCalibrationData
	* result    result of clear system calibration data
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @return   The result of clear system calibration data
	*/
	INX_API InxResult __cdecl InxSysClearCalibrationData(int dIdx);

	/**
	* @brief	Clear system user configuration
	*
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdClearUserConfiguration argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdClearUserConfiguration
	* result    result of system user configuration
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx            The detector index
	* @return   The result of system user configuration
	*/
	INX_API InxResult __cdecl InxSysClearUserConfiguration(int dIdx);

	/**
	* @brief    Read fpd temperature alarm
	*
	* @param    dIdx					The detector index
	* @param	tpHigh					High temperature alarm point (40~100, 0 is disable)
	* @param	tpShutdown				High temperature alarm to shutdown system (40~100, 0 is disable)
	* @param	tpLow					Low temperature alarm point (-50~10, 127 is disable)
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxReadTpAlarm(int dIdx, char *tpHigh, char *tpShutdown, char *tpLow);

	/**
	* @brief    Write fpd temperature alarm
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdSetTpAlarm argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdSetTpAlarm
	* result    result of write fpd temperature alarm
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx					The detector index
	* @param	tpHigh					High temperature alarm point (40~100, 0 is disable)
	* @param	tpShutdown				High temperature alarm to shutdown system (40~100, 0 is disable)
	* @param	tpLow					Low temperature alarm point (-50~10, 127 is disable)
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxWriteTpAlarm(int dIdx, char tpHigh, char tpShutdown, char tpLow);

	/**
	* @brief    Get fpd position information
	*
	* @param    dIdx					The detector index
	* @param	position				Fpd position information
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxGetFpdPosition(int dIdx, InxFpdPosition *position);

	/**
	* @brief	Set fpd auto aligment
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdPosition argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdPosition
	* result    result of set fpd auto aligment
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx					The detector index
	* @param	enableAligment			Fpd auto aligment enable(0:Disbale, 1:Enable)
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxSetFpdAutoAligment(int dIdx, char enableAligment);

	/**
	* @brief	Check condition for new acquisition
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdCheckImageStore argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdCheckImageStore
	* result    result of check condition for new acquisition
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx					The detector index
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxOpCheckImageStore(int dIdx);

	/**
	* @brief    Get Fpd HW condition
	*
	* @param    dIdx					The detector index
	* @param	condition				Fpd HW condition
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxGetFpdHwCondition(int dIdx, InxHwCondition *condition);

	/**
	* @brief    Get Fpd subsytem hotswap duration
	*
	* @param    dIdx					The detector index
	* @param	duration				Fpd hotswap duration
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxGetHotSwapDuration(int dIdx, unsigned short *duration);

	/**
	* @brief	Set Fpd subsytem hotswap duration
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdSetHotSwap argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdSetHotSwap
	* result    result of set fpd subsytem hotswap
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx					The detector index
	* @param	duration				Fpd hotswap duration (0~180)
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxSetHotSwapDuration(int dIdx, unsigned short duration);

	/**
	* @brief    Get Fpd subsytem function control
	*
	* @param    dIdx					The detector index
	* @param	funCtrl					Fpd function control
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxGetSubSysFunctionControl(int dIdx, unsigned short *funCtrl);

	/**
	* @brief	Set Fpd subsytem function control
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdSetFuncCtrl argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdSetFuncCtrl
	* result    result of set fpd subsytem subsytem function control
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx					The detector index
	* @param	duration				Fpd hotswap duration
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxSetSubSysFunctionControl(int dIdx, unsigned short funCtrl);

	/**
	* @brief    Get Fpd network status
	*
	* @param    dIdx					The detector index
	* @param	type					Fpd network type(0:ethernet, 1:Wifi)
	* @param	strength				Network strength(5:Best to 1:worst)
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxReadNetworkStatus(int dIdx, char *type, char *strength);

	/**
	* @brief    Get fpd accelerometer raw value
	*
	* @param    dIdx					The detector index
	* @param	accRaw					Fpd accelerometer raw value
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxGetFpdAccelerometer(int dIdx, InxFpdMeterAccRaw *accRaw);

	/**
	* @brief    Get fpd accelerometer calibration data
	*
	* @param    dIdx					The detector index
	* @param	accCalib				Fpd accelerometer calibration data
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxGetFpdAccCalibration(int dIdx, InxFpdMeterAccCalib *accCalib);

	/**
	* @brief	Set fpd accelerometer calibration data
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdAccelerometer argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdAccelerometer
	* result    result of set fpd accelerometer calibration data
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx					The detector index
	* @param	accCalib				Fpd accelerometer calibration data
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxSetFpdAccCalibration(int dIdx, InxFpdMeterAccCalib accCalib);

	/**
	* @brief    Get fpd gyroscope raw value
	*
	* @param    dIdx					The detector index
	* @param	gyroRaw					Fpd gyroscope raw value
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxGetFpdGyroscope(int dIdx, InxFpdMeterGyroRaw *gyroRaw);

	/**
	* @brief    Get fpd gyroscope calibration data
	*
	* @param    dIdx					The detector index
	* @param	gyroCalib				Fpd gyroCalib calibration data
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxGetFpdGyroCalibration(int dIdx, InxFpdMeterGyroCalib *gyroCalib);

	/**
	* @brief	Set fpd gyroscope calibration data
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdGyroscope argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdGyroscope
	* result    result of set fpd gyroscope calibration data
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx					The detector index
	* @param	gyroCalib				Fpd gyroscope calibration data
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxSetFpdGyroCalibration(int dIdx, InxFpdMeterGyroCalib gyroCalib);

	/**
	* @brief    Get fpd magnetometer  raw value
	*
	* @param    dIdx					The detector index
	* @param	magnetRaw				Fpd magnetometer raw value
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxGetFpdMagnetometer(int dIdx, InxFpdMeterMagnetRaw *magnetRaw);

	/**
	* @brief    Get fpd magnetometer calibration data
	*
	* @param    dIdx					The detector index
	* @param	magnetCalib				Fpd magnetometer calibration data
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxGetFpdMagnetCalibration(int dIdx, InxFpdMeterMagnetCalib *magnetCalib);

	/**
	* @brief	Set fpd magnetometer calibration data
	* The function returns immediately
	* , but the operation is not completed until
	* the InxEventCallback with InxEventIdMagnetometer argument is invoked.
	*
	* [InxEventCallback parameter]
	* dIdx      detector index
	* opType    InxEventIdMagnetometer
	* result    result of set fpd magnetometer calibration data
	* param1    NULL
	* param2    NULL
	*
	* @param    dIdx					The detector index
	* @param	magnetCalib				Fpd magnetometer calibration data
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxSetFpdMagnetCalibration(int dIdx, InxFpdMeterMagnetCalib magnetCalib);

	/**
	* @brief    Correct the raw image.All images are include the header data.
	*
	* @param    imgWidth				The image width
	* @param    imgHeight				The image height
	* @param    isCorrectAEDLine		Enable/Disable correct the AED line. 1 = Enable, 0 = Disable. 
	* @param	imageData				The raw image
	* @param	offsetData				The offset image.If the imageData input the offset correct image instead of raw image, the offsetData input 0.
	* @param	gainData				The gain map
	* @param	defectData				The defect map
	* @param	correctData				The output corrected image
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxUtilityCorrectImage(unsigned short imgWidth, unsigned short imgHeight, unsigned char isCorrectAEDLine, unsigned char *imageData,
		unsigned char *offsetData, unsigned char *gainData, unsigned char *defectData, unsigned char *correctData);

	/**
	* @brief    Correct the raw image with multiple doses.All images are include the header data.
	*
	* @param    imgWidth				The image width
	* @param    imgHeight				The image height
	* @param    isCorrectAEDLine		Enable/Disable correct the AED line. 1 = Enable, 0 = Disable.
	* @param	imageData				The raw image
	* @param	offsetData				The offset image.If the imageData input the offset correct image instead of raw image, the offsetData input 0.
	* @param	gainData1				The gain map of low dose
	* @param	gainData2				The gain map of middle dose
	* @param	gainData3				The gain map of high dose
	* @param	defectData				The defect map
	* @param	correctData				The output corrected image
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxUtilityMultiDoseCorrectImage(unsigned short imgWidth, unsigned short imgHeight, unsigned char isCorrectAEDLine, unsigned char *imageData,
		unsigned char *offsetData, unsigned char *gainData1, unsigned char *gainData2, unsigned char *gainData3, unsigned char *defectData, unsigned char *correctData);

	/**
	* @brief    Add the point defect to map.
	*
	* @param    imgWidth				The image width
	* @param    imgHeight				The image height
	* @param    coordX					Added point defect coordinate X(0 to width-1)
	* @param	coordY					Added point defect coordinate Y(0 to height-1)
	* @param	defectData				The defect map. The map is include the header data.
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxUtilityAddDefectPoint(unsigned short imgWidth, unsigned short imgHeight, unsigned short coordX, unsigned short coordY, unsigned char *defectData);

	/**
	* @brief    Add vertical line defect to map.
	*
	* @param    imgWidth				The image width
	* @param    imgHeight				The image height
	* @param    line					defective line from 0 to width-1
	* @param	defectData				The defect map. The map is include the header data.
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxUtilityAddLineDefectV(unsigned short imgWidth, unsigned short imgHeight, unsigned short line, unsigned char *defectData);

	/**
	* @brief    Add horizontal line defect to map.
	*
	* @param    imgWidth				The image width
	* @param    imgHeight				The image height
	* @param    line					defective line from 0 to height-1
	* @param	defectData				The defect map. The map is include the header data.
	* @return   Result of operation.
	*/
	INX_API InxResult __cdecl InxUtilityAddLineDefectH(unsigned short imgWidth, unsigned short imgHeight, unsigned short line, unsigned char *defectData);

	/** 
	* @brief	Generate calibration maps
	*
	* @param	width			image width
	* @param	height			image height
	* @param	startX			X start
	* @param	startY			Y start
	* @param	offsetFolder	offset folder
	* @param	lightFolder,	light folder
	* @param	spec			calibration spec
	* @param	outputFolder	output folder
	* @param	fpdSpec			fpd spec
	* @param	offsetMapName	file name of offset map
	* @param	defectMapName	file name of defect map
	* @param	gainMapName		file name of gain map
	* @return	Result of operation.
	*/
	INX_API InxResult __cdecl InxUtilityGenCalibrationMaps(unsigned short width, unsigned short height, unsigned short startX, unsigned short startY, const char *offsetFolder, const char *lightFolder, InxCalibrationSpec *spec, const char *outputFolder, InxFpdSpec *fpdSpec, const char *offsetMapName, const char *defectMapName, const char *gainMapName);

	/**
	* @brief    Read Fpd Patient Id (For Ridge)
	*
	* The function returns immediately
	*
	* @param    dIdx					The detector index
	* @param    patientID				The Patient Id (Length is INX_PATIENTID_LEN+1)
	* @return   The result of scheduling operation
	*/
	INX_API InxResult __cdecl InxReadFpdPatientId(int dIdx, unsigned char *patientID);

#ifdef __cplusplus
}
#endif

#endif