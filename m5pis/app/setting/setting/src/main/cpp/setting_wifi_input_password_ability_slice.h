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

#ifndef OHOS_SETTING_WIFI_INPUT_PASSWORD_ABILITY_SLICE_H
#define OHOS_SETTING_WIFI_INPUT_PASSWORD_ABILITY_SLICE_H

#include "ability_loader.h"
#include "common/task.h"
#include "components/ui_checkbox.h"
#include "components/ui_image_view.h"
#include "components/ui_label.h"
#include "components/ui_label_button.h"
#include "components/ui_list.h"
#include "components/ui_scroll_view.h"
#include "components/ui_view_group.h"
#include "event_listener.h"
#include "parameter.h"
#include "setting_utils.h"
#include "setting_wifi_input_password_ability_slice.h"
#include "wpa_work.h"

namespace OHOS {
class SettingWifiInputPasswordAbilitySlice : public AbilitySlice {
public:
    SettingWifiInputPasswordAbilitySlice() : headView_(nullptr), inputView_(nullptr), lablelCursorText_(nullptr),
                                             scrollView_(nullptr), rootView_(nullptr), lablelInputText_(nullptr),
                                             buttonBackListener_(nullptr) {}
    virtual ~SettingWifiInputPasswordAbilitySlice();

protected:
    void OnStart(const Want& want) override;
    void OnInactive() override;
    void OnActive(const Want& want) override;
    void OnBackground() override;
    void OnStop() override;

private:
    void SetHead();
    void SetInput();
    void AddInputKeyBoardZero();
    void SetScrollView();
    void SetButtonListener();
    UIViewGroup* headView_;
    UIViewGroup* inputView_;
    UILabel* lablelCursorText_;
    UIScrollView* scrollView_;
    RootView* rootView_;
    UILabel* lablelInputText_;
    EventListener* buttonBackListener_;

    constexpr static int CURSOR_POSITION_OFFSET = SETTING_SCALE_W(16);
    constexpr static int RECT_RADIUS = SETTING_SCALE_H(6);
    constexpr static int INPUT_X = SETTING_SCALE_W(36);
    constexpr static int INPUT_Y = SETTING_SCALE_H(108);
    constexpr static int INPUT_WIDTH = SETTING_SCALE_W(888);
    constexpr static int INPUT_HEIGHT = SETTING_SCALE_H(54);
    constexpr static int INPUT_RADIUS = SETTING_SCALE_H(32);
    constexpr static int INPUT_CURSOR_X = SETTING_SCALE_W(20);
    constexpr static int INPUT_CURSOR_Y = SETTING_SCALE_H(10);
    constexpr static int INPUT_CURSOR_WIDTH = SETTING_SCALE_W(2);
    constexpr static int INPUT_CURSOR_HEIGHT = SETTING_SCALE_H(36);
    constexpr static int INPUT_TEXT_X = SETTING_SCALE_W(24);
    constexpr static int INPUT_TEXT_Y = SETTING_SCALE_H(11);
    constexpr static int INPUT_TEXT_WIDTH = SETTING_SCALE_W(480);
    constexpr static int INPUT_TEXT_HEIGHT = SETTING_SCALE_H(38);
    constexpr static int INPUT_FONT_SIZE = SETTING_SCALE_H(28);
    constexpr static int INPUT_ENTER_X = SETTING_SCALE_W(824);
    constexpr static int INPUT_ENTER_Y = SETTING_SCALE_H(6);
    constexpr static int INPUT_ENTER_WIDTH = SETTING_SCALE_W(58);
    constexpr static int INPUT_ENTER_HEIGHT = SETTING_SCALE_H(42);
    constexpr static int INPUT_ENTER_RADIUS = SETTING_SCALE_H(32);

    constexpr static int INPUT_IMAGE_X = SETTING_SCALE_W(10);
    constexpr static int INPUT_IMAGE_Y = SETTING_SCALE_H(2);
    constexpr static int INPUT_IMAGE_WIDTH = SETTING_SCALE_H(38);
    constexpr static int INPUT_IMAGE_HEIGHT = SETTING_SCALE_H(38);

    constexpr static int BUTTON_NUM = 3;

    constexpr static int BUTTON_INTERVAL_X = SETTING_SCALE_W(172);
    constexpr static int BUTTON_INTERVAL_Y = SETTING_SCALE_H(66);
    constexpr static int BUTTON_WIDTH = SETTING_SCALE_W(160);
    constexpr static int BUTTON_HEIGHT = SETTING_SCALE_H(54);

    constexpr static int SCROLL_WIFI_INPUT_X = SETTING_SCALE_W(228);
    constexpr static int SCROLL_WIFI_INPUT_Y = SETTING_SCALE_H(198);
    constexpr static int SCROLL_WIFI_INPUT_WIDTH = SETTING_SCALE_W(530);
    constexpr static int SCROLL_WIFI_INPUT_HEIGHT = SETTING_SCALE_H(252);
};

} // namespace OHOS
#endif
