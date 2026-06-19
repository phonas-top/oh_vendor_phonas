/*
 * Copyright (c) 2020 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "scaled_image_button.h"

#include <engines/gfx/gfx_engine_manager.h>
#include <gfx_utils/color.h>

namespace OHOS {
namespace {
constexpr uint8_t ARGB8888_BYTES = 4;
constexpr uint8_t RGB888_BYTES = 3;
constexpr uint8_t RGB565_BYTES = 2;
} // namespace

ScaledImageButton::~ScaledImageButton()
{
    ClearScaledImage();
}

void ScaledImageButton::OnDraw(BufferInfo& gfxDstBuffer, const Rect& invalidatedArea)
{
    OpacityType opa = GetMixOpaScale();
    BaseGfxEngine::GetInstance()->DrawRect(gfxDstBuffer, GetOrigRect(), invalidatedArea, *buttonStyles_[state_], opa);

    Rect contentRect = GetContentRect();
    const Image* image = GetCurImageSrc();
    if (!BuildScaledImage(image, contentRect.GetWidth(), contentRect.GetHeight())) {
        DrawFallbackImage(gfxDstBuffer, invalidatedArea, opa);
        return;
    }

    Rect coords;
    coords.SetLeft(contentRect.GetLeft() + (contentRect.GetWidth() - scaledWidth_) / 2);
    coords.SetTop(contentRect.GetTop() + (contentRect.GetHeight() - scaledHeight_) / 2);
    coords.SetWidth(scaledWidth_);
    coords.SetHeight(scaledHeight_);

    Rect trunc(invalidatedArea);
    if (trunc.Intersect(trunc, contentRect)) {
        scaledImage_.DrawImage(gfxDstBuffer, coords, trunc, *buttonStyles_[state_], opa);
    }
}

bool ScaledImageButton::BuildScaledImage(const Image* image, int16_t targetWidth, int16_t targetHeight)
{
    if (image == nullptr || targetWidth <= 0 || targetHeight <= 0) {
        ClearScaledImage();
        return false;
    }

    ImageHeader header = {0};
    image->GetHeader(header);
    if (header.width == 0 || header.height == 0) {
        ClearScaledImage();
        return false;
    }

    int32_t dstWidth = targetWidth;
    int32_t dstHeight = (static_cast<int32_t>(header.height) * dstWidth + header.width / 2) / header.width;
    if (dstHeight > targetHeight) {
        dstHeight = targetHeight;
        dstWidth = (static_cast<int32_t>(header.width) * dstHeight + header.height / 2) / header.height;
    }
    if (dstWidth <= 0 || dstHeight <= 0) {
        ClearScaledImage();
        return false;
    }

    if (scaledData_ != nullptr && sourceImage_ == image && sourceWidth_ == header.width &&
        sourceHeight_ == header.height && scaledWidth_ == dstWidth && scaledHeight_ == dstHeight) {
        return true;
    }

    ImageInfo srcInfo = {};
    if (!GetSourceImageInfo(image, srcInfo)) {
        ClearScaledImage();
        return false;
    }

    ClearScaledImage();
    sourceImage_ = image;
    sourceWidth_ = header.width;
    sourceHeight_ = header.height;
    scaledWidth_ = static_cast<int16_t>(dstWidth);
    scaledHeight_ = static_cast<int16_t>(dstHeight);
    return ScaleImage(srcInfo, scaledWidth_, scaledHeight_);
}

bool ScaledImageButton::GetSourceImageInfo(const Image* image, ImageInfo& imageInfo) const
{
    if (image == nullptr) {
        return false;
    }

    const ImageInfo* srcInfo = image->GetImageInfo();
    if (srcInfo == nullptr || srcInfo->data == nullptr) {
        return false;
    }
    imageInfo = *srcInfo;
    return true;
}

bool ScaledImageButton::ScaleImage(const ImageInfo& srcInfo, int16_t dstWidth, int16_t dstHeight)
{
    uint8_t srcBytes = GetPixelByteSize(srcInfo.header.colorMode);
    if (srcInfo.data == nullptr || srcBytes == 0 || dstWidth <= 0 || dstHeight <= 0) {
        return false;
    }

    uint32_t minSrcDataSize = static_cast<uint32_t>(srcInfo.header.width) * srcInfo.header.height * srcBytes;
    if (srcInfo.dataSize != 0 && srcInfo.dataSize < minSrcDataSize) {
        return false;
    }

    uint32_t dstDataSize = static_cast<uint32_t>(dstWidth) * dstHeight * ARGB8888_BYTES;
    scaledData_ = new uint8_t[dstDataSize];
    if (scaledData_ == nullptr) {
        return false;
    }

    for (int16_t y = 0; y < dstHeight; y++) {
        uint32_t srcY = static_cast<uint32_t>(y) * srcInfo.header.height / dstHeight;
        for (int16_t x = 0; x < dstWidth; x++) {
            uint32_t srcX = static_cast<uint32_t>(x) * srcInfo.header.width / dstWidth;
            uint32_t srcIndex = srcY * srcInfo.header.width + srcX;
            uint32_t dstIndex = (static_cast<uint32_t>(y) * dstWidth + x) * ARGB8888_BYTES;
            if (!CopyPixelToArgb8888(srcInfo, srcIndex, &scaledData_[dstIndex])) {
                ClearScaledImage();
                return false;
            }
        }
    }

    scaledInfo_.header.width = dstWidth;
    scaledInfo_.header.height = dstHeight;
    scaledInfo_.header.colorMode = ARGB8888;
    scaledInfo_.dataSize = dstDataSize;
    scaledInfo_.data = scaledData_;
    return scaledImage_.SetSrc(&scaledInfo_);
}

void ScaledImageButton::DrawFallbackImage(BufferInfo& gfxDstBuffer, const Rect& invalidatedArea, OpacityType opaScale)
{
    const Image* image = GetCurImageSrc();
    if (image == nullptr) {
        return;
    }

    ImageHeader header = {0};
    image->GetHeader(header);
    if (header.width == 0 || header.height == 0) {
        return;
    }

    Rect contentRect = GetContentRect();
    Rect coords;
    coords.SetLeft(contentRect.GetLeft() + (contentRect.GetWidth() - header.width) / 2);
    coords.SetTop(contentRect.GetTop() + (contentRect.GetHeight() - header.height) / 2);
    coords.SetWidth(header.width);
    coords.SetHeight(header.height);

    Rect trunc(invalidatedArea);
    if (trunc.Intersect(trunc, contentRect)) {
        image->DrawImage(gfxDstBuffer, coords, trunc, *buttonStyles_[state_], opaScale);
    }
}

void ScaledImageButton::ClearScaledImage()
{
    scaledImage_.SetSrc(static_cast<const ImageInfo*>(nullptr));
    delete[] scaledData_;
    scaledData_ = nullptr;
    scaledInfo_ = {};
    sourceImage_ = nullptr;
    sourceWidth_ = 0;
    sourceHeight_ = 0;
    scaledWidth_ = 0;
    scaledHeight_ = 0;
}

bool ScaledImageButton::CopyPixelToArgb8888(const ImageInfo& srcInfo, uint32_t pixelIndex, uint8_t* dst)
{
    if (dst == nullptr || srcInfo.data == nullptr) {
        return false;
    }

    switch (srcInfo.header.colorMode) {
        case ARGB8888: {
            const uint8_t* src = srcInfo.data + pixelIndex * ARGB8888_BYTES;
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
            return true;
        }
        case XRGB8888: {
            const uint8_t* src = srcInfo.data + pixelIndex * ARGB8888_BYTES;
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = OPA_OPAQUE;
            return true;
        }
        case RGB888: {
            const uint8_t* src = srcInfo.data + pixelIndex * RGB888_BYTES;
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = OPA_OPAQUE;
            return true;
        }
        case RGB565: {
            const uint8_t* src = srcInfo.data + pixelIndex * RGB565_BYTES;
            uint16_t value = static_cast<uint16_t>(src[0]) | (static_cast<uint16_t>(src[1]) << 8);
            dst[0] = static_cast<uint8_t>(((value & 0x001F) * 255 + 15) / 31);
            dst[1] = static_cast<uint8_t>((((value >> 5) & 0x003F) * 255 + 31) / 63);
            dst[2] = static_cast<uint8_t>((((value >> 11) & 0x001F) * 255 + 15) / 31);
            dst[3] = OPA_OPAQUE;
            return true;
        }
        default:
            return false;
    }
}

uint8_t ScaledImageButton::GetPixelByteSize(uint8_t colorMode)
{
    switch (colorMode) {
        case ARGB8888:
        case XRGB8888:
            return ARGB8888_BYTES;
        case RGB888:
            return RGB888_BYTES;
        case RGB565:
            return RGB565_BYTES;
        default:
            return 0;
    }
}
} // namespace OHOS
