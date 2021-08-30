#include "stdafx.h"
#include "UniImgToDcm.h"


CUniImgToDcm::CUniImgToDcm()
{
}


CUniImgToDcm::~CUniImgToDcm()
{
}

OFCondition CUniImgToDcm::evaluateFromFileOptions(int nTemplate, Image2Dcm& converter, CString strFilePath)
{
	OFCondition cond;
	CStringA strFilePathA;
	strFilePathA = strFilePath;
	OFString tempStr = strFilePathA;
	// Parse command line options dealing with DICOM file import
	if (nTemplate == 0) // from dataset
	{
		converter.setTemplateFile(tempStr);
	}
	if (nTemplate == 1) // from study
	{
		converter.setStudyFrom(tempStr);
	}
	if (nTemplate == 2) // from series
	{

		converter.setSeriesFrom(tempStr);
	}
	if (nTemplate == 3) // instance
	{
		converter.setIncrementInstanceNumber(OFTrue);
	}
	// Return success
	return EC_Normal;
}


OFCondition CUniImgToDcm::startConversion(CString strInputFile, CString strOutputFile, CString strTemplateFile, CString strImageType)
{
	// Main class for controlling conversion
	Image2Dcm i2d;
	// Output plugin to use (i.e. SOP class to write)
	I2DOutputPlug *outPlug = NULL;
	// Input plugin to use (i.e. file format to read)
	I2DImgSource *inputPlug = NULL;
	// Group length encoding mode for output DICOM file
	E_GrpLenEncoding grpLengthEnc = EGL_recalcGL;
	// Item and Sequence encoding mode for output DICOM file
	E_EncodingType lengthEnc = EET_ExplicitLength;
	// Padding mode for output DICOM file
	E_PaddingEncoding padEnc = EPD_noChange;
	// File pad length for output DICOM file
	OFCmdUnsignedInt filepad = 0;
	// Item pad length for output DICOM file
	OFCmdUnsignedInt itempad = 0;
	// Write only pure dataset, i.e. without meta header
	E_FileWriteMode writeMode = EWM_fileformat;
	// Override keys are applied at the very end of the conversion "pipeline"
	OFList<OFString> overrideKeys;
	// The transfer syntax proposed to be written by output plugin
	E_TransferSyntax writeXfer;

	OFString pixDataFile, outputFile, tempStr;
	CStringA strInputFileA, strOutputFileA, strImageTypeA;
	strInputFileA = strInputFile;		strOutputFileA = strOutputFile; strImageTypeA = strImageType;

	// set file path
	if (strInputFileA.GetLength() > 0 && strOutputFileA.GetLength() > 0)
	{
		pixDataFile = strInputFileA;
		outputFile = strOutputFileA;
	}
	else
	{
		return makeOFCondition(OFM_dcmdata, 18, OF_error, "No inputfile name or outfile name");
	}
	// select data type		
	if (strImageTypeA == "JPEG")
	{
		inputPlug = new I2DJpegSource();
	}
	else if (strImageTypeA == "BMP")
	{
		inputPlug = new I2DBmpSource();
	}
	else
	{
		return makeOFCondition(OFM_dcmdata, 18, OF_error, "No plugin for selected input format available");
	}


	// Find out which plugin to use
	outPlug = new I2DOutputPlugSC();
	
	// write file
	writeMode = EWM_fileformat; // writeMode = EWM_dataset;
	grpLengthEnc = EGL_recalcGL;
	lengthEnc = EET_ExplicitLength;
	filepad = 0;
	itempad = 0;
	/*
	cmd.beginOptionBlock();
	if (cmd.findOption("--group-length-recalc")) grpLengthEnc = EGL_recalcGL;
	if (cmd.findOption("--group-length-create")) grpLengthEnc = EGL_withGL;
	if (cmd.findOption("--group-length-remove")) grpLengthEnc = EGL_withoutGL;
	cmd.endOptionBlock();

	cmd.beginOptionBlock();
	if (cmd.findOption("--length-explicit"))  lengthEnc = EET_ExplicitLength;
	if (cmd.findOption("--length-undefined")) lengthEnc = EET_UndefinedLength;
	cmd.endOptionBlock();

	cmd.beginOptionBlock();
	if (cmd.findOption("--padding-off"))
	{
		filepad = 0;
		itempad = 0;
	}
	else if (cmd.findOption("--padding-create"))
	{
		OFCmdUnsignedInt opt_filepad; OFCmdUnsignedInt opt_itempad;
		app.checkValue(cmd.getValueAndCheckMin(opt_filepad, 0));
		app.checkValue(cmd.getValueAndCheckMin(opt_itempad, 0));
		itempad = opt_itempad;
		filepad = opt_filepad;
	}
	cmd.endOptionBlock();

	// create override attribute dataset (copied from findscu code)
	if (cmd.findOption("--key", 0, OFCommandLine::FOM_FirstFromLeft))
	{
		const char *ovKey = NULL;
		do {
			app.checkValue(cmd.getValue(ovKey));
			overrideKeys.push_back(ovKey);
		} while (cmd.findOption("--key", 0, OFCommandLine::FOM_NextFromLeft));
	}
	i2d.setOverrideKeys(overrideKeys);
	*/
	// Test for ISO Latin 1 option
	OFBool insertLatin1 = OFTrue;
	i2d.setISOLatin1(insertLatin1);

	// evaluate validity checking options
	OFBool insertType2 = OFTrue;
	OFBool inventType1 = OFTrue;
	OFBool doChecks = OFTrue;
	
	i2d.setValidityChecking(doChecks, insertType2, inventType1);
	outPlug->setValidityChecking(doChecks, insertType2, inventType1);

	// evaluate --xxx-from options and transfer syntax options
	OFCondition cond;
	cond = evaluateFromFileOptions(1, i2d, strTemplateFile);
	if (cond.bad())
	{
		delete outPlug; outPlug = NULL;
		delete inputPlug; inputPlug = NULL;
		return cond;
	}

	if (strImageTypeA == "JPEG")
	{
		I2DJpegSource *jpgSource = OFstatic_cast(I2DJpegSource*, inputPlug);
		if (!jpgSource)
		{
			delete outPlug; outPlug = NULL;
			delete inputPlug; inputPlug = NULL;
			return EC_MemoryExhausted;
		}
		//if (cmd.findOption("--disable-progr"))
			jpgSource->setProgrSupport(OFFalse);
		//if (cmd.findOption("--disable-ext"))
			jpgSource->setExtSeqSupport(OFFalse);
		//if (cmd.findOption("--insist-on-jfif"))
			jpgSource->setInsistOnJFIF(OFTrue);
		//if (cmd.findOption("--keep-appn"))
			jpgSource->setKeepAPPn(OFTrue);
	}
	inputPlug->setImageFile(pixDataFile);

	/* make sure data dictionary is loaded */
	if (!dcmDataDict.isDictionaryLoaded())
	{
		return makeOFCondition(OFM_dcmdata, 18, OF_error, "no data dictionary loaded, check environment variable");;
	}

	DcmDataset *resultObject = NULL;
	
	// starting convert
	cond = i2d.convert(inputPlug, outPlug, resultObject, writeXfer);

	if (cond.good())
	{
		if (writeXfer > EXS_Unknown && writeXfer > EXS_BigEndianExplicit)
		{
			//DJLSDecoderRegistration::registerCodecs();
			cond = resultObject->chooseRepresentation(EXS_LittleEndianExplicit, NULL);
			//DJLSDecoderRegistration::cleanup();
		}
		// Save
		if (cond.good())
		{
			writeXfer = EXS_LittleEndianExplicit;
			if (resultObject->canWriteXfer(EXS_LittleEndianExplicit))
			{
				DcmFileFormat dcmff(resultObject);
				cond = dcmff.saveFile(outputFile.c_str(), writeXfer, lengthEnc, grpLengthEnc, padEnc, OFstatic_cast(Uint32, filepad), OFstatic_cast(Uint32, itempad), writeMode);
			}
		}
	}

	// Cleanup and return
	delete outPlug; outPlug = NULL;
	delete inputPlug; inputPlug = NULL;
	delete resultObject; resultObject = NULL;

	return cond;
}