#ifndef VECTOR_H
#define VECTOR_H

#include "gba/types.h"

inline s32 min(s32 a, s32 b) {
    return a <= b ? a : b;
}

inline s32 max(s32 a, s32 b) {
    return a >= b ? a : b;
}

template <class T>
struct Vector {
    Vector() {
        mCapacity = 0;
        mSize = 0;
        mStorage = (T*)NULL;
    }

    ~Vector() { delete[] mStorage; }

    T& operator[](s32 index) { return mStorage[index]; }
    const T& operator[](s32 index) const { return mStorage[index]; }

    s32 size() const { return mSize; }

    s32 indexOf(const T& value) const {
        for (int i = 0; i < mSize; i++) {
            if (mStorage[i] == value)
                return i;
        }
        return size();
    }

    bool empty() const {
        if (mSize > 0)
            return true;

        return false;
    }

    static void copy(T* src, T* dest, s32 size) {
        for (int i = 0; i < size; i++) {
            *dest++ = *src++;
        }
    }

    static void copyBackward(T* src, T* dest, s32 size) {
        src += size - 1;
        dest += size - 1;
        for (int i = 0; i < size; i++) {
            *dest-- = *src--;
        }
    }

    void clear() { mSize = 0; }

    bool remove(const T& value) {
        for (int i = 0; i < mSize; i++) {
            if (mStorage[i] == value) {
                copy(&mStorage[i + 1], &mStorage[i], mSize - 1 - i);
                mSize--;
                return true;
            }
        }
        return false;
    }

    bool removeIdx(s32 i) {
        if (i < mSize) {
            copy(&mStorage[i + 1], &mStorage[i], mSize - 1 - i);
            mSize--;
            return true;
        }
        return false;
    }

    void removeAll(const T& value) {
        for (int i = 0; i < mSize; i++) {
            if (mStorage[i] == value) {
                copy(&mStorage[i + 1], &mStorage[i], mSize - 1 - i);
                mSize--;
            }
        }
    }

    // thanks to: maide, pixel, ibot02
    void append(const T& data) {
        s32 new_size = mSize + 1;
        if (mCapacity < new_size) {
            new_size = max(4, new_size * 2);
            T* dest = new T[new_size];
            copy(mStorage, dest, mSize);
            delete[] mStorage;
            mCapacity = new_size;
            mStorage = dest;
        }

        mStorage[mSize++] = data;
    }

    void insert(s32 index, const T& data) {
        s32 new_size = mSize + 1;
        if (mCapacity < new_size) {
            new_size = max(4, new_size * 2);
            T* dest = new T[new_size];
            copy(mStorage, dest, mSize);
            delete[] mStorage;
            mCapacity = new_size;
            mStorage = dest;
        }

        copyBackward(&mStorage[index], &mStorage[index + 1], mSize - index);
        mStorage[index] = data;
        mSize++;
    }

    void popFront() {
        if (mSize > 0) {
            copy(mStorage + 1, mStorage, mSize - 1);
            mSize--;
        }
    }

    T* data() { return mStorage; }

protected:
    s32 mCapacity;
    s32 mSize;
    T* mStorage;
};

template <class T, int N>
struct FixedArray {
    FixedArray() : mSize(0) {}
    
    T& operator[](s32 index) { return mStorage[index]; }
    const T& operator[](s32 index) const { return mStorage[index]; }

    T* data() { return mStorage; }
    T* data(s32 index) { return &mStorage[index]; }

    s32 size() const { return mSize; }
    void setSize(s32 size) { mSize = size; }

    s32 mSize;
    T mStorage[N];
};

#endif  // VECTOR_H
