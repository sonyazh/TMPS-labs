#pragma once

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

class Device;

class IHomeComponent {
public:
    virtual ~IHomeComponent() = default;

    virtual const std::string& name() const = 0;
    virtual void setPower(bool on) = 0;
    virtual std::string powerStatus() const = 0;
    virtual void collectDevices(std::vector<Device*>& devices) = 0;
    virtual IHomeComponent* find(const std::string& name) = 0;
    virtual void display(std::ostream& output, std::size_t indentation) const = 0;
};

class Device final : public IHomeComponent {
public:
    explicit Device(std::string name);

    const std::string& name() const override;
    void setPower(bool on) override;
    std::string powerStatus() const override;
    void collectDevices(std::vector<Device*>& devices) override;
    IHomeComponent* find(const std::string& name) override;
    void display(std::ostream& output, std::size_t indentation) const override;
    bool isOn() const;

private:
    std::string name_;
    bool on_ = false;
};

class Room final : public IHomeComponent {
public:
    explicit Room(std::string name);

    const std::string& name() const override;
    void add(std::unique_ptr<IHomeComponent> component);
    void setPower(bool on) override;
    std::string powerStatus() const override;
    void collectDevices(std::vector<Device*>& devices) override;
    IHomeComponent* find(const std::string& name) override;
    void display(std::ostream& output, std::size_t indentation) const override;

private:
    std::string name_;
    std::vector<std::unique_ptr<IHomeComponent>> children_;
};
