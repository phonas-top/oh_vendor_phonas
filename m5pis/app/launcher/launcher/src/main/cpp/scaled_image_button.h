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

#ifndef OHOS_SCALED_IMAGE_BUTTON_H
#define OHOS_SCALED_IMAGE_BUTTON_H

#include <components/ui_label_button.h>
#include <common/image.h>

namespace OHOS {
class ScaledImageButton : public UILabelButton {
public:
    ScaledImageButton() = default;
    ~ScaledImageButton() override;

    void OnDraw(BufferInfo& gfxDstBuffer, const Rect& invalidatedArea) override;

private:
    bool BuildScaledImage(const Image* image, int16_t targetWidth, int16_t targetHeight);
    bool GetSourceImageInfo(const Image* image, ImageInfo& imageInfo) const;
    bool ScaleImage(const ImageInfo& srcInfo, int16_t dstWidth, int16_t dstHeight);
    void DrawFallbackImage(BufferInfo& gfxDstBuffer, const Rect& invalidatedArea, OpacityType opaScale);
    void ClearScaledImage();

    static bool CopyPixelToArgb8888(const ImageInfo& srcInfo, uint32_t pixelIndex, uint8_t* dst);
    static uint8_t GetPixelByteSize(uint8_t colorMode);

    Image scaledImage_;
    ImageInfo scaledInfo_ {};
    uint8_t* scaledData_ { nullptr };
    const Image* sourceImage_ { nullptr };
    uint16_t sourceWidth_ { 0 };
    uint16_t sourceHeight_ { 0 };
    int16_t scaledWidth_ { 0 };
    int16_t scaledHeight_ { 0 };
};
} // namespace OHOS

#endif // OHOS_SCALED_IMAGE_BUTTON_H
