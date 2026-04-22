#include <jni.h>
#include <string>
#include <algorithm>
#include <climits>
#include <vector>
#include <android/log.h>

#define LOG_TAG "JNI_DEMO"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

jstring drk_helloFromJNI(JNIEnv* env, jobject) {
    return env->NewStringUTF("Hello from C++ via JNI !");
}

jint drk_factorial(JNIEnv* env, jobject, jint drk_n) {
    if (drk_n < 0) return -1;
    long long drk_fact = 1;
    for (int drk_i = 1; drk_i <= drk_n; drk_i++) {
        drk_fact *= drk_i;
        if (drk_fact > INT_MAX) return -2;
    }
    return static_cast<jint>(drk_fact);
}

jstring drk_reverseString(JNIEnv* env, jobject, jstring drk_javaString) {
    if (drk_javaString == nullptr) return env->NewStringUTF("Erreur : nulle");
    const char* drk_chars = env->GetStringUTFChars(drk_javaString, nullptr);
    std::string drk_s(drk_chars);
    env->ReleaseStringUTFChars(drk_javaString, drk_chars);
    std::reverse(drk_s.begin(), drk_s.end());
    return env->NewStringUTF(drk_s.c_str());
}

jint drk_sumArray(JNIEnv* env, jobject, jintArray drk_array) {
    if (drk_array == nullptr) return -1;
    jsize drk_len = env->GetArrayLength(drk_array);
    jint* drk_elements = env->GetIntArrayElements(drk_array, nullptr);
    long long drk_sum = 0;
    for (jsize drk_i = 0; drk_i < drk_len; drk_i++) drk_sum += drk_elements[drk_i];
    env->ReleaseIntArrayElements(drk_array, drk_elements, 0);
    return (drk_sum > INT_MAX) ? -3 : static_cast<jint>(drk_sum);
}

jlong drk_benchmarkNative(JNIEnv* env, jobject, jint drk_iterations) {
    long long drk_count = 0;
    for (int drk_i = 0; drk_i < drk_iterations; drk_i++) drk_count += drk_i;
    return static_cast<jlong>(drk_count);
}

jintArray drk_multiplyMatrices(JNIEnv* env, jobject, jintArray drk_a, jintArray drk_b) {
    jint* drk_A = env->GetIntArrayElements(drk_a, nullptr);
    jint* drk_B = env->GetIntArrayElements(drk_b, nullptr);
    jint drk_res[4];
    drk_res[0] = drk_A[0]*drk_B[0] + drk_A[1]*drk_B[2];
    drk_res[1] = drk_A[0]*drk_B[1] + drk_A[1]*drk_B[3];
    drk_res[2] = drk_A[2]*drk_B[0] + drk_A[3]*drk_B[2];
    drk_res[3] = drk_A[2]*drk_B[1] + drk_A[3]*drk_B[3];
    env->ReleaseIntArrayElements(drk_a, drk_A, JNI_ABORT);
    env->ReleaseIntArrayElements(drk_b, drk_B, JNI_ABORT);
    jintArray drk_result = env->NewIntArray(4);
    env->SetIntArrayRegion(drk_result, 0, 4, drk_res);
    return drk_result;
}

jboolean drk_hasForbiddenChars(JNIEnv* env, jobject, jstring drk_s) {
    const char* drk_chars = env->GetStringUTFChars(drk_s, nullptr);
    std::string drk_str(drk_chars);
    env->ReleaseStringUTFChars(drk_s, drk_chars);
    return (drk_str.find('@') != std::string::npos || drk_str.find('#') != std::string::npos);
}

static const JNINativeMethod methods[] = {
    {"helloFromJNI", "()Ljava/lang/String;", (void*)drk_helloFromJNI},
    {"factorial", "(I)I", (void*)drk_factorial},
    {"reverseString", "(Ljava/lang/String;)Ljava/lang/String;", (void*)drk_reverseString},
    {"sumArray", "([I)I", (void*)drk_sumArray},
    {"benchmarkNative", "(I)J", (void*)drk_benchmarkNative},
    {"multiplyMatrices", "([I[I)[I", (void*)drk_multiplyMatrices},
    {"hasForbiddenChars", "(Ljava/lang/String;)Z", (void*)drk_hasForbiddenChars}
};

JNIEXPORT jint JNI_OnLoad(JavaVM* vm, void*) {
    JNIEnv* env;
    if (vm->GetEnv((void**)&env, JNI_VERSION_1_6) != JNI_OK) return JNI_ERR;
    jclass clazz = env->FindClass("com/example/jnidemo/MainActivity");
    if (clazz == nullptr) return JNI_ERR;
    if (env->RegisterNatives(clazz, methods, sizeof(methods) / sizeof(methods[0])) < 0) return JNI_ERR;
    return JNI_VERSION_1_6;
}