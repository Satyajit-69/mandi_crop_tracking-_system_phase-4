#ifndef cropExceptions_H
#define cropExceptions_H

#include <stdexcept>
#include <string>

class CropSystemException : public std::runtime_error
{
public:
    explicit CropSystemException(const std::string &msg)
        : std::runtime_error(msg) {}
};

class InvalidInputException : public CropSystemException
{
public:
    explicit InvalidInputException(const std::string &msg)
        : CropSystemException("Invalid Input: " + msg) {}
};

class DuplicateIDException : public CropSystemException
{
public:
    explicit DuplicateIDException(int id)
        : CropSystemException("Duplicate Crop ID detected: " + std::to_string(id)) {}
};

class RecordNotFoundException : public CropSystemException
{
public:
    explicit RecordNotFoundException(int id)
        : CropSystemException("Record not found for Crop ID: " + std::to_string(id)) {}
};

class FileIOException : public CropSystemException
{
public:
    explicit FileIOException(const std::string &msg)
        : CropSystemException("File Error: " + msg) {}
};

#endif