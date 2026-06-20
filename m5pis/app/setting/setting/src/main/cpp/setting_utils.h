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

#ifndef OHOS_SETTING_UTILS_H
#define OHOS_SETTING_UTILS_H

#include "components/ui_image_view.h"
#include "components/ui_view_group.h"
#include "graphic_config.h"

namespace OHOS {
#define DE_IMAGE_BACK "/storage/app/run/com.huawei.setting/setting/assets/setting/resources/base/media/back.png"
#define DE_IMAGE_FORWORD \
    "/storage/app/run/com.huawei.setting/setting/assets/setting/resources/base/media/forward.png"
#define DE_IMAGE_ENTER "/storage/app/run/com.huawei.setting/setting/assets/setting/resources/base/media/enter.png"
#define DE_IMAGE_APP "/storage/app/run/com.huawei.setting/setting/assets/setting/resources/base/media/app.png"
#define DE_FONT_OTF "SourceHanSansSC-Regular.otf"

#define SETTING_DESIGN_WIDTH 960
#define SETTING_DESIGN_HEIGHT 480
#define SETTING_SCALE_W(value) ((((value) * HORIZONTAL_RESOLUTION) + (SETTING_DESIGN_WIDTH / 2)) / SETTING_DESIGN_WIDTH)
#define SETTING_SCALE_H(value) ((((value) * VERTICAL_RESOLUTION) + (SETTING_DESIGN_HEIGHT / 2)) / SETTING_DESIGN_HEIGHT)

#define DE_ROOT_X 0
#define DE_ROOT_Y 0
#define DE_ROOT_WIDTH HORIZONTAL_RESOLUTION
#define DE_ROOT_HEIGHT VERTICAL_RESOLUTION
#define DE_ROOT_BACKGROUND_COLOR Color::ColorTo32(Color::Black())

#define DE_SCROLL_X 8
#define DE_SCROLL_Y 38
#define DE_SCROLL_WIDTH 304
#define DE_SCROLL_HEIGHT 202
#define DE_SCROLL_COLOR Color::ColorTo32(Color::Black())

#define DE_HEAD_X  0
#define DE_HEAD_Y  0
#define DE_HEAD_WIDTH 120
#define DE_HEAD_HEIGHT 36

#define DE_HEAD_IMAGE_X 12
#define DE_HEAD_IMAGE_Y 9
#define DE_HEAD_IMAGE_WIDTH 18
#define DE_HEAD_IMAGE_HEIGHT 18

#define DE_HEAD_TEXT_X 40
#define DE_HEAD_TEXT_Y 5
#define DE_HEAD_TEXT_WIDTH 80
#define DE_HEAD_TEXT_HEIGHT 26
#define DE_HEAD_TEXT_SIZE 20
#define DE_HEAD_TEXT_COLOR Color::ColorTo32(Color::White())

#define DE_BUTTON_WIDTH 304
#define DE_BUTTON_HEIGHT 42
#define DE_BUTTON_BACKGROUND_COLOR Color::ColorTo32(Color::GetColorFromRGB(0x33, 0x33, 0x33))
#define DE_BUTTON_RADIUS 6

#define DE_TITLE_TEXT_X 10
#define DE_TITLE_TEXT_Y 8
#define DE_TITLE_TEXT_WIDTH 220
#define DE_TITLE_TEXT_HEIGHT 24
#define DE_TITLE_TEXT_SIZE 18
#define DE_TITLE_TEXT_COLOR Color::ColorTo32(Color::White())

#define DE_SUBTITLE_TEXT_WIDTH 210
#define DE_SUBTITLE_TEXT_HEIGHT 18
#define DE_SUBTITLE_TEXT_COLOR Color::ColorTo32(Color::GetColorFromRGB(0x9F, 0x9F, 0x9F))
#define DE_SUBTITLE_TEXT_SIZE 14

#define DE_FORWARD_IMG_X 286
#define DE_FORWARD_IMG_Y 16
#define DE_FORWARD_IMG_WIDTH 10
#define DE_FORWARD_IMG_HEIGHT 10

#define DE_TOGGLE_BUTTON_WIDTH 42
#define DE_TOGGLE_BUTTON_HEIGHT 26
#define DE_TOGGLE_BUTTON_X 252
#define DE_TOGGLE_BUTTON_Y 8

#define DE_ITEM_INTERVAL 46
#define DE_CONTENT_FONT_SIZE 16
#define DE_OPACITY_ALL 255

void DeleteChildren(UIView *view);
void SetSettingImage(UIImageView *imageView, const char *src, int16_t x, int16_t y, int16_t width, int16_t height);
}
#endif
