/*
 * Copyright (C) 2016 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "android.hardware.tv.input@1.0-service"
#include <android-base/logging.h>
#include <log/log.h>
#include <string.h>

#include "RkOutputManager.h"
using namespace android;

namespace rockchip {
namespace hardware {
namespace outputmanager {
namespace V1_0 {
namespace implementation {

RkOutputManager::RkOutputManager(hw_output_device* dev){
    mHwOutput = dev;
}

RkOutputManager::~RkOutputManager() {
}

Return<void> RkOutputManager::initial()
{
    mHwOutput->initialize(mHwOutput, NULL);
    return Void();
}

Return<Result> RkOutputManager::setMode(Display display, const hidl_string& mode)
{
    std::string modeStd(mode.c_str());

    mHwOutput->setMode(mHwOutput, display, modeStd.c_str());
    return Result::OK;
}

Return<Result> RkOutputManager::set3DMode(const hidl_string& mode)
{
    std::string modeStd(mode.c_str());
    mHwOutput->set3DMode(mHwOutput, modeStd.c_str());
    return Result::OK;
}

Return<Result> RkOutputManager::setGamma(Display display, uint32_t size, const hidl_vec<uint16_t>& r, const hidl_vec<uint16_t>& g, const hidl_vec<uint16_t>& b)
{
    uint16_t red[size];
    uint16_t green[size];
    uint16_t blue[size];
    Result res = Result::UNKNOWN;
    int ret = 0;

    for (uint32_t i=0;i<size;i++){
        red[i] = r[i];
        green[i] = g[i];
        blue[i] = b[i];
    }

    ret = mHwOutput->setGamma(mHwOutput, display, size, red, green, blue);
    if (ret == 0)
        res = Result::OK;
    return res;
}

Return<Result> RkOutputManager::set3DLut(Display display, uint32_t size, const hidl_vec<uint16_t>& r, const hidl_vec<uint16_t>& g, const hidl_vec<uint16_t>& b)
{
    uint16_t red[size];
    uint16_t green[size];
    uint16_t blue[size];
    Result res = Result::UNKNOWN;
    int ret = 0;

    for (uint32_t i=0;i<size;i++){
        red[i] = r[i];
        green[i] = g[i];
        blue[i] = b[i];
    }

    ret = mHwOutput->set3DLut(mHwOutput, display, size, red, green, blue);
    if (ret == 0)
        res = Result::OK;
    return res;
}

Return<Result> RkOutputManager::setBrightness(Display display, uint32_t value)
{
    mHwOutput->setBrightness(mHwOutput, display, value);
    return Result::OK;
}

Return<Result> RkOutputManager::setContrast(Display display, uint32_t value)
{
    mHwOutput->setContrast(mHwOutput, display, value);
    return Result::OK;
}

Return<Result> RkOutputManager::setSaturation(Display display, uint32_t value)
{
    mHwOutput->setSat(mHwOutput, display, value);
    return Result::OK;
}

Return<Result> RkOutputManager::setHue(Display display, uint32_t value)
{
    mHwOutput->setHue(mHwOutput, display, value);
    return Result::OK;
}

Return<Result> RkOutputManager::setScreenScale(Display display, uint32_t direction, uint32_t value)
{
    mHwOutput->setScreenScale(mHwOutput, display, direction, value);
    return Result::OK;
}

Return<Result> RkOutputManager::setHdrMode(Display display, uint32_t hdrmode)
{
    mHwOutput->setHdrMode(mHwOutput, display, hdrmode);
    return Result::OK;
}

Return<Result> RkOutputManager::setColorMode(Display display, const hidl_string& mode)
{
    std::string modeStd(mode.c_str());

    mHwOutput->setColorMode(mHwOutput, display, modeStd.c_str());
    return Result::OK;
}

Return<void> RkOutputManager::getCurCorlorMode(Display display, getCurCorlorMode_cb hidl_cb)
{
    hidl_string hidl_mode;
    char mCurMode[256];
    int ret = mHwOutput->getCurColorMode(mHwOutput, display, mCurMode);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    hidl_mode = mCurMode;
    hidl_cb(res, hidl_mode);
    return Void();
}

Return<void> RkOutputManager::getCurMode(Display display, getCurMode_cb _hidl_cb)
{
    hidl_string hidl_mode;
    char mCurMode[256];
    int ret = mHwOutput->getCurMode(mHwOutput, display, mCurMode);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;
    hidl_mode = mCurMode;
    _hidl_cb(res, hidl_mode);
    return Void();
}

Return<void> RkOutputManager::getNumConnectors(Display display, getNumConnectors_cb _hidl_cb)
{
    int numConnectors;
    int ret = mHwOutput->getNumConnectors(mHwOutput, display, &numConnectors);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, numConnectors);
    ALOGV("%s:%d numConnectors:%d ", __FUNCTION__, __LINE__, numConnectors);
	return Void();
}

Return<void> RkOutputManager::getConnectState(Display display, getConnectState_cb _hidl_cb)
{
    int state;
    int ret = mHwOutput->getConnectorState(mHwOutput, display, &state);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, state);
    ALOGV("%s:%d state:%d ", __FUNCTION__, __LINE__, state);
    return Void();
}

Return<void> RkOutputManager::getBuiltIn(Display display, getBuiltIn_cb _hidl_cb)
{
    int builtin;
    int ret = mHwOutput->getBuiltIn(mHwOutput, display, &builtin);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, builtin);
    ALOGV("%s:%d builtin:%d ", __FUNCTION__, __LINE__, builtin);
    return Void();
}

Return<void> RkOutputManager::getCorlorModeConfigs(Display display, getCorlorModeConfigs_cb _hidl_cb)
{
    int capa[2];
    int ret = mHwOutput->getColorConfigs(mHwOutput, display, capa);
    Result res = Result::UNKNOWN;
    hidl_vec<uint32_t> hidl_cfgs;

    if (ret == 0) {
        res = Result::OK;
        hidl_cfgs.resize(2);
        hidl_cfgs[0] = capa[0];
        hidl_cfgs[1] = capa[1];
    }

    _hidl_cb(res, hidl_cfgs);
    ALOGV("%s:%d hidl_cfgs:%d %d", __FUNCTION__, __LINE__, hidl_cfgs[0], hidl_cfgs[1]);
    return Void();
}

Return<void> RkOutputManager::getOverscan(Display display, getOverscan_cb _hidl_cb)
{
    uint32_t mOverscans[4];
    int ret = mHwOutput->getOverscan(mHwOutput, display, mOverscans);
    hidl_vec<uint32_t> hidl_overscan;
    Result res = Result::UNKNOWN;

    if (ret == 0) {
        res = Result::OK;
        hidl_overscan.resize(4);
        for (int i=0;i<4;i++)
            hidl_overscan[i] = mOverscans[i];
    }

    _hidl_cb(res, hidl_overscan);
    ALOGV("%s:%d hidl_overscan:%d %d %d %d", __FUNCTION__, __LINE__,
          hidl_overscan[0], hidl_overscan[1], hidl_overscan[2], hidl_overscan[3]);
    return Void();
}

Return<void> RkOutputManager::getBcsh(Display display, getBcsh_cb _hidl_cb)
{
    uint32_t mBcshs[4];
    int ret = mHwOutput->getBcsh(mHwOutput, display, mBcshs);
    hidl_vec<uint32_t> hidl_bcsh;
    Result res = Result::UNKNOWN;

    if (ret == 0) {
        res = Result::OK;
        hidl_bcsh.resize(4);
        for (int i=0;i<4;i++)
            hidl_bcsh[i] = mBcshs[i];
    }

    ALOGV("%s:%d bcsh:%d %d %d %d", __FUNCTION__, __LINE__, hidl_bcsh[0], hidl_bcsh[1], hidl_bcsh[2], hidl_bcsh[3]);
    _hidl_cb(res, hidl_bcsh);
    return Void();
}

Return<void> RkOutputManager::getDisplayModes(Display display, getDisplayModes_cb _hidl_cb)
{
    drm_mode_t* mModes = NULL;
    uint32_t size=0;
    mModes = mHwOutput->getDisplayModes(mHwOutput, display, &size);
    Result res = Result::UNKNOWN;
    hidl_vec<RkDrmMode> mDisplayModes;

    if (mModes != NULL) {
        res = Result::OK;
        mDisplayModes.resize((size_t)size);
        ALOGV("RkOutputManager::getDisplayModes .size = %d", (int)mDisplayModes.size());
        for (uint32_t i=0;i<size;i++) {
            mDisplayModes[i].width = mModes[i].width;
            mDisplayModes[i].height = mModes[i].height;
            mDisplayModes[i].refreshRate = mModes[i].refreshRate;
            mDisplayModes[i].clock = mModes[i].clock;
            mDisplayModes[i].flags = mModes[i].flags;
            mDisplayModes[i].interlaceFlag = mModes[i].interlaceFlag ;
            mDisplayModes[i].yuvFlag = mModes[i].yuvFlag;
            mDisplayModes[i].connectorId = mModes[i].connectorId;
            mDisplayModes[i].mode_type = mModes[i].mode_type;
            mDisplayModes[i].idx = mModes[i].idx;
            mDisplayModes[i].hsync_start = mModes[i].hsync_start;
            mDisplayModes[i].hsync_end = mModes[i].hsync_end ;
            mDisplayModes[i].htotal = mModes[i].htotal;
            mDisplayModes[i].hskew = mModes[i].hskew;
            mDisplayModes[i].vsync_start = mModes[i].vsync_start;
            mDisplayModes[i].vsync_end = mModes[i].vsync_end;
            mDisplayModes[i].vtotal = mModes[i].vtotal;
            mDisplayModes[i].vscan = mModes[i].vscan;
        }
    }

    _hidl_cb(res, mDisplayModes);
    if (mModes)
        free(mModes);
    return Void();
}

Return<void> RkOutputManager::getConnectorInfo(getConnectorInfo_cb _hidl_cb)
{
    connector_info_t* mInfo = NULL;
    uint32_t size=0;
    mInfo = mHwOutput->getConnectorInfo(mHwOutput, &size);
    Result res = Result::UNKNOWN;
    hidl_vec<RkConnectorInfo> mRkConnectorInfo;

    if (mInfo != NULL) {
        res = Result::OK;
        mRkConnectorInfo.resize((size_t)size);
        for (uint32_t i=0;i<size;i++) {
            mRkConnectorInfo[i].type = mInfo[i].type;
            mRkConnectorInfo[i].id = mInfo[i].id;
            mRkConnectorInfo[i].state = mInfo[i].state;
        }
    }

    _hidl_cb(res, mRkConnectorInfo);
    if (mInfo)
        free(mInfo);
    return Void();
}

Return<Result> RkOutputManager::updateDispHeader()
{
    Result res = Result::UNKNOWN;
    int ret = mHwOutput->updateDispHeader(mHwOutput);
    if(ret == 0){
        res = Result::OK;
    }
    return res;
}

Return<Result> RkOutputManager::setSWBrightness(Display display, uint32_t value)
{
    mHwOutput->setSWBrightness(mHwOutput, display, value);
    return Result::OK;
}

Return<void> RkOutputManager::getSWBrightness(Display display, getSWBrightness_cb _hidl_cb)
{
    int bright;
    int ret = mHwOutput->getSWBrightness(mHwOutput, display, &bright);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, bright);
    ALOGV("%s:%d bright:%d ", __FUNCTION__, __LINE__, bright);
    return Void();
}

Return<Result> RkOutputManager::setSWContrast(Display display, uint32_t value)
{
    mHwOutput->setSWContrast(mHwOutput, display, value);
    return Result::OK;
}

Return<void> RkOutputManager::getSWContrast(Display display, getSWContrast_cb _hidl_cb)
{
    int contrast;
    int ret = mHwOutput->getSWContrast(mHwOutput, display, &contrast);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, contrast);
    ALOGV("%s:%d contrast:%d ", __FUNCTION__, __LINE__, contrast);
    return Void();
}

Return<Result> RkOutputManager::setSWSaturation(Display display, uint32_t value)
{
    mHwOutput->setSWSaturation(mHwOutput, display, value);
    return Result::OK;
}

Return<void> RkOutputManager::getSWSaturation(Display display, getSWSaturation_cb _hidl_cb)
{
    int saturation;
    int ret = mHwOutput->getSWSaturation(mHwOutput, display, &saturation);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, saturation);
    ALOGV("%s:%d saturation:%d ", __FUNCTION__, __LINE__, saturation);
    return Void();
}

Return<Result> RkOutputManager::setSWHue(Display display, uint32_t value)
{
    mHwOutput->setSWHue(mHwOutput, display, value);
    return Result::OK;
}

Return<void> RkOutputManager::getSWHue(Display display, getSWHue_cb _hidl_cb)
{
    int hue;
    int ret = mHwOutput->getSWHue(mHwOutput, display, &hue);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, hue);
    ALOGV("%s:%d hue:%d ", __FUNCTION__, __LINE__, hue);
    return Void();
}

Return<Result> RkOutputManager::setRGain(Display display, uint32_t value)
{
    mHwOutput->setRGain(mHwOutput, display, value);
    return Result::OK;
}

Return<void> RkOutputManager::getRGain(Display display, getRGain_cb _hidl_cb)
{
    int rgain;
    int ret = mHwOutput->getRGain(mHwOutput, display, &rgain);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, rgain);
    ALOGV("%s:%d rgain:%d ", __FUNCTION__, __LINE__, rgain);
    return Void();
}

Return<Result> RkOutputManager::setGGain(Display display, uint32_t value)
{
    mHwOutput->setGGain(mHwOutput, display, value);
    return Result::OK;
}

Return<void> RkOutputManager::getGGain(Display display, getGGain_cb _hidl_cb)
{
    int ggain;
    int ret = mHwOutput->getGGain(mHwOutput, display, &ggain);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, ggain);
    ALOGV("%s:%d ggain:%d ", __FUNCTION__, __LINE__, ggain);
    return Void();
}

Return<Result> RkOutputManager::setBGain(Display display, uint32_t value)
{
    mHwOutput->setBGain(mHwOutput, display, value);
    return Result::OK;
}

Return<void> RkOutputManager::getBGain(Display display, getBGain_cb _hidl_cb)
{
    int bgain;
    int ret = mHwOutput->getBGain(mHwOutput, display, &bgain);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, bgain);
    ALOGV("%s:%d bgain:%d ", __FUNCTION__, __LINE__, bgain);
    return Void();
}

Return<Result> RkOutputManager::setCscEnable(bool enable)
{
    mHwOutput->setCscEnable(mHwOutput, enable);
    return Result::OK;
}

Return<Result> RkOutputManager::setDciEnable(bool enable)
{
    mHwOutput->setDciEnable(mHwOutput, enable);
    return Result::OK;
}

Return<Result> RkOutputManager::setAcmEnable(bool enable)
{
    mHwOutput->setAcmEnable(mHwOutput, enable);
    return Result::OK;
}

Return<Result> RkOutputManager::setPqEnable(bool enable)
{
    mHwOutput->setPqEnable(mHwOutput, enable);
    return Result::OK;
}

Return<Result> RkOutputManager::setBCSHMode(Display display, uint32_t index)
{
    mHwOutput->setBCSHMode(mHwOutput, display, index);
    return Result::OK;
}

Return<Result> RkOutputManager::setWhiteBalanceMode(Display display, uint32_t index)
{
    mHwOutput->setWhiteBalanceMode(mHwOutput, display, index);
    return Result::OK;
}

Return<Result> RkOutputManager::setAcmMode(Display display, uint32_t index)
{
    mHwOutput->setAcmMode(mHwOutput, display, index);
    return Result::OK;
}

Return<Result> RkOutputManager::setDciMode(Display display, uint32_t index)
{
    mHwOutput->setDciMode(mHwOutput, display, index);
    return Result::OK;
}

Return<Result> RkOutputManager::setGammaMode(Display display, uint32_t index)
{
    mHwOutput->setGammaMode(mHwOutput, display, index);
    return Result::OK;
}

Return<Result> RkOutputManager::set3DLutMode(Display display, uint32_t index)
{
    mHwOutput->set3DLutMode(mHwOutput, display, index);
    return Result::OK;
}

Return<void> RkOutputManager::getBCSHMode(Display display, getBCSHMode_cb _hidl_cb)
{
    int index;
    int ret = mHwOutput->getBCSHMode(mHwOutput, display, &index);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, index);
    ALOGV("%s:%d index:%d ", __FUNCTION__, __LINE__, index);
    return Void();
}

Return<void> RkOutputManager::getWhiteBalanceMode(Display display, getWhiteBalanceMode_cb _hidl_cb)
{
    int index;
    int ret = mHwOutput->getWhiteBalanceMode(mHwOutput, display, &index);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, index);
    ALOGV("%s:%d index:%d ", __FUNCTION__, __LINE__, index);
    return Void();
}

Return<void> RkOutputManager::getAcmMode(Display display, getAcmMode_cb _hidl_cb)
{
    int index;
    int ret = mHwOutput->getAcmMode(mHwOutput, display, &index);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, index);
    ALOGV("%s:%d index:%d ", __FUNCTION__, __LINE__, index);
    return Void();
}

Return<void> RkOutputManager::getDciMode(Display display, getDciMode_cb _hidl_cb)
{
    int index;
    int ret = mHwOutput->getDciMode(mHwOutput, display, &index);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, index);
    ALOGV("%s:%d index:%d ", __FUNCTION__, __LINE__, index);
    return Void();
}

Return<void> RkOutputManager::getGammaMode(Display display, getGammaMode_cb _hidl_cb)
{
    int index;
    int ret = mHwOutput->getGammaMode(mHwOutput, display, &index);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, index);
    ALOGV("%s:%d index:%d ", __FUNCTION__, __LINE__, index);
    return Void();
}

Return<void> RkOutputManager::get3DLutMode(Display display, get3DLutMode_cb _hidl_cb)
{
    int index;
    int ret = mHwOutput->get3DLutMode(mHwOutput, display, &index);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, index);
    ALOGV("%s:%d index:%d ", __FUNCTION__, __LINE__, index);
    return Void();
}

Return<Result> RkOutputManager::setPresetBcsh(Display display, uint32_t path, uint32_t index, uint32_t brightness, uint32_t contrast, uint32_t saturation, uint32_t hue)
{
    Result res = Result::UNKNOWN;
    int ret = 0;
    ret = mHwOutput->setPresetBcsh(mHwOutput, display, path, index, brightness, contrast, saturation, hue);
    if (ret == 0)
        res = Result::OK;
    return res;
}

Return<Result> RkOutputManager::setPresetWhiteBalance(Display display, uint32_t path, uint32_t index, uint32_t rgain, uint32_t ggain, uint32_t bgain)
{
    Result res = Result::UNKNOWN;
    int ret = 0;
    ret = mHwOutput->setPresetWhiteBalance(mHwOutput, display, path, index, rgain, ggain, bgain);
    if (ret == 0)
        res = Result::OK;
    return res;
}

Return<Result> RkOutputManager::setPresetGamma(Display display, uint32_t path, uint32_t index, uint32_t size, const hidl_vec<uint16_t>& r, const hidl_vec<uint16_t>& g, const hidl_vec<uint16_t>& b)
{
    uint16_t red[size];
    uint16_t green[size];
    uint16_t blue[size];
    Result res = Result::UNKNOWN;
    int ret = 0;

    for (uint32_t i=0;i<size;i++){
        red[i] = r[i];
        green[i] = g[i];
        blue[i] = b[i];
    }

    ret = mHwOutput->setPresetGamma(mHwOutput, display, path, index, size, red, green, blue);
    if (ret == 0)
        res = Result::OK;
    return res;
}

Return<Result> RkOutputManager::setPreset3DLut(Display display, uint32_t path, uint32_t index, uint32_t size, const hidl_vec<uint16_t>& r, const hidl_vec<uint16_t>& g, const hidl_vec<uint16_t>& b)
{
    uint16_t red[size];
    uint16_t green[size];
    uint16_t blue[size];
    Result res = Result::UNKNOWN;
    int ret = 0;

    for (uint32_t i=0;i<size;i++){
        red[i] = r[i];
        green[i] = g[i];
        blue[i] = b[i];
    }

    ret = mHwOutput->setPreset3DLut(mHwOutput, display, path, index, size, red, green, blue);
    if (ret == 0)
        res = Result::OK;
    return res;
}

Return<void> RkOutputManager::getPresetBcsh(Display display, uint32_t path, uint32_t index, getPresetBcsh_cb _hidl_cb)
{
    uint32_t brightness, contrast, saturation, hue;
    int ret = mHwOutput->getPresetBcsh(mHwOutput, display, path, index, &brightness, &contrast, &saturation, &hue);
    hidl_vec<uint32_t> hidl_bcsh;
    Result res = Result::UNKNOWN;

    if (ret == 0) {
        res = Result::OK;
        hidl_bcsh.resize(4);
        hidl_bcsh[0] = brightness;
		hidl_bcsh[1] = contrast;
		hidl_bcsh[2] = saturation;
		hidl_bcsh[3] = hue;
    }

    ALOGV("%s:%d bcsh:%d %d %d %d", __FUNCTION__, __LINE__, hidl_bcsh[0], hidl_bcsh[1], hidl_bcsh[2], hidl_bcsh[3]);
    _hidl_cb(res, hidl_bcsh);
    return Void();
}

Return<void> RkOutputManager::getPresetWhiteBalance(Display display, uint32_t path, uint32_t index, getPresetWhiteBalance_cb _hidl_cb)
{
    uint32_t rgain, ggain, bgain;
    int ret = mHwOutput->getPresetWhiteBalance(mHwOutput, display, path, index, &rgain, &ggain, &bgain);
    hidl_vec<uint32_t> hidl_rgbgain;
    Result res = Result::UNKNOWN;

    if (ret == 0) {
        res = Result::OK;
        hidl_rgbgain.resize(3);
        hidl_rgbgain[0] = rgain;
		hidl_rgbgain[1] = ggain;
		hidl_rgbgain[2] = bgain;
    }

    ALOGV("%s:%d rgb gain:%d %d %d", __FUNCTION__, __LINE__, hidl_rgbgain[0], hidl_rgbgain[1], hidl_rgbgain[2]);
    _hidl_cb(res, hidl_rgbgain);
    return Void();
}

Return<void> RkOutputManager::getPresetGamma(Display display, uint32_t path, uint32_t index, getPresetGamma_cb _hidl_cb)
{
    uint16_t red[1024];
    uint16_t green[1024];
    uint16_t blue[1024];
    uint32_t size;
    int ret = mHwOutput->getPresetGamma(mHwOutput, display, path, index, &size, red, green, blue);
    hidl_vec<uint16_t> hidl_gamma;
    Result res = Result::UNKNOWN;

    if (ret == 0) {
        res = Result::OK;
        hidl_gamma.resize(size * 3);
		for (int i = 0; i < 1024; i++) {
			hidl_gamma[i] = red[i];
			hidl_gamma[1024 + i] = green[i];
			hidl_gamma[2*1024 + i] = blue[i];
		}
    }
    _hidl_cb(res, hidl_gamma);
    return Void();
}

Return<void> RkOutputManager::getPreset3DLut(Display display, uint32_t path, uint32_t index, getPreset3DLut_cb _hidl_cb)
{
    uint16_t red[4913];
    uint16_t green[4913];
    uint16_t blue[4913];
    uint32_t size;
    int ret = mHwOutput->getPreset3DLut(mHwOutput, display, path, index, &size, red, green, blue);
    hidl_vec<uint16_t> hidl_3d_lut;
    Result res = Result::UNKNOWN;

    if (ret == 0) {
        res = Result::OK;
        hidl_3d_lut.resize(size * 3);
		for (int i = 0; i < 4913; i++) {
			hidl_3d_lut[i] = red[i];
			hidl_3d_lut[4913 + i] = green[i];
			hidl_3d_lut[2*4913 + i] = blue[i];
		}
    }
    _hidl_cb(res, hidl_3d_lut);
    return Void();
}

Return<Result> RkOutputManager::setWhiteBalance(Display display, uint32_t rgain, uint32_t ggain, uint32_t bgain)
{
    mHwOutput->setWhiteBalance(mHwOutput, display, rgain, ggain, bgain);
    return Result::OK;
}

Return<Result> RkOutputManager::set3DLutPath(Display display, const hidl_string& path)
{
    std::string pathStd(path.c_str());
    mHwOutput->set3DLutPath(mHwOutput, display, pathStd.c_str());
    return Result::OK;
}

Return<Result> RkOutputManager::setSharpEnable( bool enable)
{
    mHwOutput->setSharpEnable(mHwOutput, enable);
    return Result::OK;
}

Return<void> RkOutputManager::getSharpMode(Display display, getSharpMode_cb _hidl_cb)
{
    int index;
    int ret = mHwOutput->getSharpMode(mHwOutput, display, &index);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, index);
    ALOGV("%s:%d index:%d ", __FUNCTION__, __LINE__, index);
    return Void();
}

Return<Result> RkOutputManager::setSharpMode(Display display, uint32_t index)
{
    mHwOutput->setSharpMode(mHwOutput, display, index);
    return Result::OK;
}

Return<Result> RkOutputManager::setAiPqEnable(bool aisd, bool aisr, bool aimemc, bool aidc)
{
    mHwOutput->setAiPqEnable(mHwOutput, aisd, aisr, aimemc, aidc);
    return Result::OK;
}

Return<void> RkOutputManager::getSharpPeakingGain(Display display, getSharpPeakingGain_cb _hidl_cb)
{
    int value;
    int ret = mHwOutput->getSharpPeakingGain(mHwOutput, display, &value);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, value);
    ALOGV("%s:%d value:%d ", __FUNCTION__, __LINE__, value);
    return Void();
}

Return<Result> RkOutputManager::setSharpPeakingGain(Display display, uint32_t value)
{
    mHwOutput->setSharpPeakingGain(mHwOutput, display, value);
    return Result::OK;
}

Return<void> RkOutputManager::getPqEnable(getPqEnable_cb _hidl_cb)
{
    int ret = mHwOutput->getPqEnable(mHwOutput);
    Result res = Result::OK;
    _hidl_cb(res, ret);
    ALOGV("%s:%d ret:%d ", __FUNCTION__, __LINE__, ret);
    return Void();
}

Return<void> RkOutputManager::getAiPqEnable(getAiPqEnable_cb _hidl_cb)
{
    bool aisd = false;
    bool aisr = false;
    bool aimemc = false;
    bool aidc = false;
    int ret = mHwOutput->getAiPqEnable(mHwOutput, &aisd, &aisr, &aimemc, &aidc);
    hidl_vec<bool> hidl_ret;
    Result res = Result::UNKNOWN;

    if (ret == 0) {
        res = Result::OK;
        hidl_ret.resize(4);
        hidl_ret[0] = aisd;
        hidl_ret[1] = aisr;
        hidl_ret[2] = aimemc;
        hidl_ret[3] = aidc;
    }
    _hidl_cb(res, hidl_ret);
    return Void();
}

Return<void> RkOutputManager::getCscEnable(getCscEnable_cb _hidl_cb)
{
    int ret = mHwOutput->getCscEnable(mHwOutput);
    Result res = Result::OK;
    _hidl_cb(res, ret);
    ALOGV("%s:%d ret:%d ", __FUNCTION__, __LINE__, ret);
    return Void();
}

Return<void> RkOutputManager::getAcmEnable(getAcmEnable_cb _hidl_cb)
{
    int ret = mHwOutput->getAcmEnable(mHwOutput);
    Result res = Result::OK;
    _hidl_cb(res, ret);
    ALOGV("%s:%d ret:%d ", __FUNCTION__, __LINE__, ret);
    return Void();
}

Return<void> RkOutputManager::getDciEnable(getDciEnable_cb _hidl_cb)
{
    int ret = mHwOutput->getDciEnable(mHwOutput);
    Result res = Result::OK;
    _hidl_cb(res, ret);
    ALOGV("%s:%d ret:%d ", __FUNCTION__, __LINE__, ret);
    return Void();
}

Return<void> RkOutputManager::getSharpEnable(getSharpEnable_cb _hidl_cb)
{
    int ret = mHwOutput->getSharpEnable(mHwOutput);
    Result res = Result::OK;
    _hidl_cb(res, ret);
    ALOGV("%s:%d ret:%d ", __FUNCTION__, __LINE__, ret);
    return Void();
}

Return<Result> RkOutputManager::setHdcpEnable(Display display, bool enable)
{
    mHwOutput->setHdcpEnable(mHwOutput, display, enable);
    return Result::OK;
}

Return<void> RkOutputManager::getHdcpEnableStatus(Display display, getHdcpEnableStatus_cb _hidl_cb)
{
    int status;
    int ret = mHwOutput->getHdcpEnableStatus(mHwOutput, display, &status);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, status);
    ALOGV("%s:%d status:%d ", __FUNCTION__, __LINE__, status);
    return Void();
}

Return<Result> RkOutputManager::setHdcpType(Display display, uint32_t type)
{
    mHwOutput->setHdcpType(mHwOutput, display, type);
    return Result::OK;
}

Return<void> RkOutputManager::getHdcpEncryptedStatus(Display display, getHdcpEncryptedStatus_cb _hidl_cb)
{
    int status;
    int ret = mHwOutput->getHdcpEncryptedStatus(mHwOutput, display, &status);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, status);
    ALOGV("%s:%d status:%d ", __FUNCTION__, __LINE__, status);
    return Void();
}

Return<Result> RkOutputManager::setDviStatus(Display display, uint32_t value)
{
    mHwOutput->setDviStatus(mHwOutput, display, value);
    return Result::OK;
}

Return<void> RkOutputManager::getDviStatus(Display display, getDviStatus_cb _hidl_cb)
{
    int value;
    int ret = mHwOutput->getDviStatus(mHwOutput, display, &value);
    Result res = Result::UNKNOWN;

    if (ret == 0)
        res = Result::OK;

    _hidl_cb(res, value);
    ALOGV("%s:%d value:%d ", __FUNCTION__, __LINE__, value);
    return Void();
}

Return<void> RkOutputManager::saveConfig()
{
    mHwOutput->saveConfig(mHwOutput);
    return Void();
}

Return<void> RkOutputManager::hotPlug()
{
    mHwOutput->hotplug(mHwOutput);
    return Void();
}

Return<void> RkOutputManager::getModeState(const hidl_string& mode, getModeState_cb _hidl_cb)
{
    Result res = Result::UNKNOWN;
    hidl_string state = 0;
    char tmpPriority[256];
    int ret = mHwOutput->getModeState(mHwOutput, mode.c_str(), tmpPriority);
    if (ret == 0)
    {
        res = Result::OK;
    }
    state = tmpPriority;
    _hidl_cb(res, state);
    return Void();
}

Return<Result> RkOutputManager::setModeState(const hidl_string& mode, const hidl_string& state)
{
    Result res = Result::UNKNOWN;
    int ret = mHwOutput->setModeState(mHwOutput, mode.c_str(), state.c_str());
    if(ret == 0){
        res = Result::OK;
    }
    return res;
}

Return<void> RkOutputManager::getHdrResolutionSupported(Display display, const hidl_string &mode, getHdrResolutionSupported_cb _hidl_cb)
{
    Result res = Result::UNKNOWN;
    uint32_t supported = 0;
    int ret = mHwOutput->getHdrResolutionSupported(mHwOutput, display, mode.c_str(), &supported);
    if (ret == 0)
    {
        res = Result::OK;
    }
    _hidl_cb(res, supported);
    return Void();
}

IRkOutputManager *HIDL_FETCH_IRkOutputManager(const char * /* name */)
{
    struct hw_output_device*   mHwOutput;
    const hw_module_t* hw_module = nullptr;
    int ret = hw_get_module(HW_OUTPUT_HARDWARE_MODULE_ID, &hw_module);

    if (ret == 0) {
        ret = hw_output_open(hw_module, &mHwOutput);
        if (ret == 0) {
            return new RkOutputManager(mHwOutput);
        } else {
            LOG(ERROR) << "Passthrough failed to load legacy HAL.";
            return nullptr;
        }
    }
    else {
        LOG(ERROR) << "hw_get_module " << HWC_HARDWARE_MODULE_ID
                   << " failed: " << ret;
        return nullptr;
    }
}

}  // namespace implementation
}  // namespace V1_0
}  // namespace composer
}  // namespace hardware
}  // namespace vendor
