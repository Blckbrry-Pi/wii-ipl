#ifndef TEXTINPUT_BASE_H
#define TEXTINPUT_BASE_H

#include <revolution/types.h>

#include <revolution/mem/allocator.h>

#include <nw4r/ut/list.h>

namespace textinput {
    class Manager;
    namespace predictlang {
        class LayoutByNW4R;
    }
    namespace keyboard {
        namespace signwindow {
            class LayoutByNW4R;
        }
    }  // namespace keyboard

    typedef enum Language {
        JP = 0,
        USA,
        UK,
        FR,
        DE,
        IT,
        SP,
        NL,
        CN,
        KR,

        LanguageEnd
    } Language;

    typedef enum Destination {
        DST_JP = 0,
        DST_US,
        DST_EU,
        DST_CN,
        DST_KR,

        DST_Last
    } Destination;

    // TODO: Location?
    typedef enum HVKCode {
        HVKCODE_NONE = 0,

        HVKCODE_ESCAPE,  // Escape

        // Main typing keypad keys
        HVKCODE_TOGGLE_KANJI,   // (Backtick/tilde)
        HVKCODE_TAB,            // Tab
        HVKCODE_CAPS_LOCK,      // Caps Lock
        HVKCODE_SHIFT,          // Shift
        HVKCODE_CTRL,           // Ctrl
        HVKCODE_ALT,            // Alt
        HVKCODE_SPACE_SPECIAL,  // Gui + Space
        HVKCODE_ENTER,          // Enter
        HVKCODE_BACKSPACE,      // Backspace
        HVKCODE_GUI,            // Gui
        HVKCODE_APPLICATION,    // Application

        // Idk what this is
        HVKCODE_UNUSED_13,

        // Language change keys
        HVKCODE_INTL_5,  // International 5
        HVKCODE_INTL_4,  // International 4
        HVKCODE_INTL_2,  // International 2
        HVKCODE_LANG_1,  // Lang 1
        HVKCODE_LANG_2,  // Lang 2

        // Navigation keys (and num lock I guess)
        HVKCODE_INSERT,       // Insert
        HVKCODE_DELETE,       // Delete
        HVKCODE_HOME,         // Home
        HVKCODE_END,          // End
        HVKCODE_PAGE_UP,      // Page Up
        HVKCODE_PAGE_DOWN,    // Page Down
        HVKCODE_PRINT_SCRN,   // Print Screen
        HVKCODE_SCROLL_LOCK,  // Scroll Lock
        HVKCODE_PAUSE,        // Pause
        HVKCODE_NUM_LOCK,     // Num Lock

        // Arrow keys
        HVKCODE_ARROW_U,  // Up arrow
        HVKCODE_ARROW_D,  // Down arrow
        HVKCODE_ARROW_L,  // Left arrow
        HVKCODE_ARROW_R,  // Right arrow

        // Function keys
        HVKCODE_F1,   // F1
        HVKCODE_F2,   // F2
        HVKCODE_F3,   // F3
        HVKCODE_F4,   // F4
        HVKCODE_F5,   // F5
        HVKCODE_F6,   // F6
        HVKCODE_F7,   // F7
        HVKCODE_F8,   // F8
        HVKCODE_F9,   // F9
        HVKCODE_F10,  // F10
        HVKCODE_F11,  // F11
        HVKCODE_F12,  // F12
    } HVKCode;

    class Base {
    public:
        virtual ~Base() {}                               // 0x08
        virtual void create(MEMAllocator* allocator) {}  // 0x0C
        virtual void init() {}                           // 0x10
    };

    class CommandSender;
    class CommandReceiver : public Base {
    public:
        typedef enum INPUT_COMMAND {
            INPUT_COMMAND_0 = 0,             // 0
            INPUT_COMMAND_1,                 // 1 Backspace
            INPUT_COMMAND_2,                 // 2 Delete Forward
            INPUT_COMMAND_3,                 // 3
            INPUT_COMMAND_4,                 // 4 (might not exist)
            INPUT_COMMAND_5,                 // 5
            INPUT_COMMAND_6,                 // 6 Confirm Input
            INPUT_COMMAND_7,                 // 7
            INPUT_COMMAND_8,                 // 8
            INPUT_COMMAND_9,                 // 9
            INPUT_COMMAND_10,                // 10
            INPUT_COMMAND_11,                // 11
            INPUT_COMMAND_12,                // 12 (might not exist)
            INPUT_COMMAND_13,                // 13
            INPUT_COMMAND_POINT_TRIG,        // 14
            INPUT_COMMAND_POINT_RELEASE,     // 15
            INPUT_COMMAND_POINT_HOLD,        // 16
            INPUT_COMMAND_17,                // 17
            INPUT_COMMAND_18,                // 18 Update Translate Mode
            INPUT_COMMAND_19,                // 19 Change Kana Mode
            INPUT_COMMAND_20,                // 20 Set Fix Mode
            INPUT_COMMAND_21,                // 21
            INPUT_COMMAND_22,                // 22
            INPUT_COMMAND_23,                // 23
            INPUT_COMMAND_24,                // 24 Do Scroll
            INPUT_COMMAND_25,                // 25 Toggle Kana Dakuten
            INPUT_COMMAND_26,                // 26 Toggle Kana Handakuten
            INPUT_COMMAND_27,                // 27 Cycle Kana (Normal -> Dakuten -> Handakuten -> Small -> Normal)
            INPUT_COMMAND_28,                // 28 Toggle Kana Small
            INPUT_COMMAND_SET_PREDICT_MODE,  // 29
            INPUT_COMMAND_30,                // 30
            INPUT_COMMAND_GET_PREDICT_MODE,  // 31
            INPUT_COMMAND_32,                // 32
            INPUT_COMMAND_33,                // 33
            INPUT_COMMAND_34,                // 34
            INPUT_COMMAND_35,                // 35 Clip String to Max Row Count
            INPUT_COMMAND_36,                // 36 Set String Length
            INPUT_COMMAND_37,                // 37
            INPUT_COMMAND_38,                // 38 Process HW Keyboard Code
            INPUT_COMMAND_39,                // 39 Dead Key Confirm
            INPUT_COMMAND_40,                // 40
            INPUT_COMMAND_41,                // 41 Notify Mode Changed
            INPUT_COMMAND_42,                // 42 Left Arrow Pressed
            INPUT_COMMAND_43,                // 43 Right Arrow Pressed
            INPUT_COMMAND_44,                // 44 Up Arrow Pressed
            INPUT_COMMAND_45,                // 45 Down Arrow Pressed
            INPUT_COMMAND_46,                // 46 Shift Tapped(?)
            INPUT_COMMAND_47,                // 47
        } INPUT_COMMAND;
        struct ChangePredictMode {
            int ePredictMode;    // 0x0
            u8 bPredictEnabled;  // 0x4
        };
        typedef struct Scroll {
            bool absY;  // 0x00
            f32 x;      // 0x04
            f32 y;      // 0x08
        } Scroll;
        struct Command3Or5Data {
            wchar_t ch;                      // 0x0
            u16 inputMode;                   // 0x2
            bool unk_0x4;                    // 0x4
            bool unk_0x5;                    // 0x5
            bool unk_0x6;                    // 0x6
            bool unk_0x7;                    // 0x7
            const void* paneNameToCharCode;  // 0x8
        };

        struct Command0Data {
            wchar_t ch;               // 0x0
            u32 inputFlags;           // 0x4
            u8 bCopyTranslateModes;   // 0x8
            u8 bUseCombiningAccents;  // 0x9
            u32 unk_0xC;              // 0xC, not sure if this exists???
        };

        struct ChangeKanaModeData {
            bool bKanaOn;  // 0x0
            // u8 _padding_0x1[3];  // 0x1
        };
        struct SetFixModeData {
            bool bFixOn;  // 0x0
            // u8 _padding_0x1[3];  // 0x1
        };

        struct Command38Data {  // HWKB Ctrl Code
            HVKCode ctrlCode;   // 0x0
            u32 flags;          // 0x4
        };

        struct FormPress {
            struct FormPressData {
                u32 targetLine;
            };

            u32 flag;             // 0x0
            FormPressData* data;  // 0x4
        };

        CommandReceiver() { clearSender(); }

        virtual void clearSender();
        virtual void onCommand(INPUT_COMMAND command, void* data);
        virtual void addSender(CommandSender* cmdSend) { nw4r::ut::List_Append(&mSenderList, cmdSend); }

    private:
        nw4r::ut::List mSenderList;  // 0x04
    };

    class CommandSender : public Base {
    public:
        CommandSender() : mpCommandReceiver(NULL) {}

        virtual void setCommandReceiver(CommandReceiver* cmdRecv);  // 0x14
        virtual void sendCommand(u32 command, void* data) {         // 0x18
            if (mpCommandReceiver)
                mpCommandReceiver->onCommand((CommandReceiver::INPUT_COMMAND)command, data);
        }
        virtual void updateFromReceiver(u32 command, void* data) {}  // 0x1C

        nw4r::ut::Link mLink;  // 0x04

    private:
        CommandReceiver* mpCommandReceiver;  // 0x0C
    };
}  // namespace textinput

#endif  // TEXTINPUT_BASE_H
