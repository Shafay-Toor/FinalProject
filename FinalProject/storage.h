#pragma once
#ifndef STORAGE_H
#define STORAGE_H
template <typename T>//this is used becasue complier dont know what upcoming datatype is, this .h is used for all types patient,doc,admin
class Storage
{
private:
    T** data;
    int count;

public:
    Storage()
    {
        data = new T*[100];
        count = 0;
    }

    void add(T* item)
    {
        *(data +count) = item;
        count++;
    }

    T* findById(int id)
    {
        for (int i = 0; i < count; i++) {
            if ((*(data + i))->getId() == id){
                return *(data + i);
            }
        }
        return nullptr;
    }

    void remove(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if ((*(data + i))->getId() == id)
            {
                delete* (data + i);
                for (int j = i; j < count - 1; j++) {
                    *(data + j) = *(data + j + 1);
                }
                *(data + count - 1) = nullptr;
                count--;
                return;
             }
        }
    }

    int size()
    {
        return count;
    }

    T** getAll()
    {
        return data;
    }

    ~Storage()
    {
        for (int i = 0; i < count; i++)
            delete data[i];
        delete[] data;
    }


};
#endif