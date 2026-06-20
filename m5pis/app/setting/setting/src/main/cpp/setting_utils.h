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

#define DE_SCROLL_X SETTING_SCALE_W(36)
#define DE_SCROLL_Y SETTING_SCALE_H(72)
#define DE_SCROLL_WIDTH SETTING_SCALE_W(888)
#define DE_SCROLL_HEIGHT SETTING_SCALE_H(408)
#define DE_SCROLL_COLOR Color::ColorTo32(Color::Black())

#define DE_HEAD_X  0
#define DE_HEAD_Y  0
#define DE_HEAD_WIDTH SETTING_SCALE_W(300)
#define DE_HEAD_HEIGHT SETTING_SCALE_H(72)

#define DE_HEAD_IMAGE_X SETTING_SCALE_W(39)
#define DE_HEAD_IMAGE_Y SETTING_SCALE_H(16)
#define DE_HEAD_IMAGE_WIDTH SETTING_SCALE_H(30)
#define DE_HEAD_IMAGE_HEIGHT SETTING_SCALE_H(30)

#define DE_HEAD_TEXT_X SETTING_SCALE_W(100)
#define DE_HEAD_TEXT_Y SETTING_SCALE_H(12)
#define DE_HEAD_TEXT_WIDTH SETTING_SCALE_W(180)
#define DE_HEAD_TEXT_HEIGHT SETTING_SCALE_H(56)
#define DE_HEAD_TEXT_SIZE SETTING_SCALE_H(32)
#define DE_HEAD_TEXT_COLOR Color::ColorTo32(Color::White())

#define DE_BUTTON_WIDTH SETTING_SCALE_W(888)
#define DE_BUTTON_HEIGHT SETTING_SCALE_H(89)
#define DE_BUTTON_BACKGROUND_COLOR Color::ColorTo32(Color::GetColorFromRGB(0x33, 0x33, 0x33))
#define DE_BUTTON_RADIUS SETTING_SCALE_H(16)

#define DE_TITLE_TEXT_X SETTING_SCALE_W(18)
#define DE_TITLE_TEXT_Y SETTING_SCALE_H(28)
#define DE_TITLE_TEXT_WIDTH SETTING_SCALE_W(400)
#define DE_TITLE_TEXT_HEIGHT SETTING_SCALE_H(50)
#define DE_TITLE_TEXT_SIZE SETTING_SCALE_H(26)
#define DE_TITLE_TEXT_COLOR Color::ColorTo32(Color::White())

#define DE_SUBTITLE_TEXT_WIDTH SETTING_SCALE_W(400)
#define DE_SUBTITLE_TEXT_HEIGHT SETTING_SCALE_H(40)
#define DE_SUBTITLE_TEXT_COLOR Color::ColorTo32(Color::GetColorFromRGB(0x9F, 0x9F, 0x9F))
#define DE_SUBTITLE_TEXT_SIZE SETTING_SCALE_H(24)

#define DE_FORWARD_IMG_X SETTING_SCALE_W(855)
#define DE_FORWARD_IMG_Y SETTING_SCALE_H(24)
#define DE_FORWARD_IMG_WIDTH SETTING_SCALE_H(12)
#define DE_FORWARD_IMG_HEIGHT SETTING_SCALE_H(12)

#define DE_TOGGLE_BUTTON_X SETTING_SCALE_W(816)
#define DE_TOGGLE_BUTTON_Y SETTING_SCALE_H(14)

#define DE_ITEM_INTERVAL SETTING_SCALE_H(95)
#define DE_CONTENT_FONT_SIZE SETTING_SCALE_H(28)
#define DE_OPACITY_ALL 255

void DeleteChildren(UIView *view);
}
#endif
