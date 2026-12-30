LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE    := FullscreenSplash
LOCAL_SRC_FILES := main.cpp $(subst $(LOCAL_PATH)/,,$(wildcard $(LOCAL_PATH)/include/mod/*.cpp))
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include
LOCAL_CPPFLAGS  += -std=c++17 -O2
LOCAL_LDLIBS    := -llog -ldl
include $(BUILD_SHARED_LIBRARY)
