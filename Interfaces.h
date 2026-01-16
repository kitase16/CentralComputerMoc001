#pragma once
#include <cstdint>
#include <ctime>
#include <vector>
#include <string>
#include <memory>

#define INTERFACE_VERSION 1
#define interface struct

interface IUpdatable
{
	virtual void Update(std::intmax_t deltaTime) = 0;
	virtual ~IUpdatable() = default;
};

template<class R>
interface IRead{
	virtual const R Read(std::intmax_t offset, std::intmax_t size) = 0;
	virtual ~IRead() = default;
};
template<class R>
interface IWrite{
	virtual void Write(std::intmax_t offset, const R& data, std::intmax_t size) = 0;
	virtual ~IWrite() = default;
};
template<class R>
interface IReadWrite : public IRead<R>, public IWrite<R>
{
	virtual ~IReadWrite() = default;
};

interface IInput{
	virtual bool InPut(std::intmax_t Code) const = 0;
	virtual ~IInput() = default;
};
interface IOutput{
	virtual void OutPut(std::intmax_t  Code)  = 0;
	virtual ~IOutput() = default;
};
interface IInputOutput : public IInput, public IOutput
{
	virtual ~IInputOutput() = default;
};
interface I_IO_Object : public IReadWrite<std::uint8_t>, public IInputOutput
{
	virtual ~I_IO_Object() = default; 
};
interface ISerializable
{
	virtual void Serialize(IWrite<std::uint8_t>& writer) const = 0;
	virtual void Deserialize(IRead<std::uint8_t>& reader) = 0;
	virtual ~ISerializable() = default;
};
interface ICloneable
{
	virtual ICloneable* Clone() const = 0;
	virtual ~ICloneable() = default;
};
interface INamed
{
	virtual const char* GetName() const = 0;
	virtual void SetName(const char* name) = 0;
	virtual ~INamed() = default;
};
interface IVersioned
{
	virtual std::int32_t GetVersion() const = 0;
	virtual ~IVersioned() = default;
};
interface IIdentifiable
{
	virtual std::int64_t GetID() const = 0;
	virtual void SetID(std::int64_t id) = 0;
	virtual ~IIdentifiable() = default;
};
interface IDescribable
{
	virtual const char* GetDescription() const = 0;
	virtual void SetDescription(const char* description) = 0;
	virtual ~IDescribable() = default;
};
interface ITimestamped
{
	virtual std::time_t GetTimestamp() const = 0;
	virtual void SetTimestamp(std::time_t timestamp) = 0;
	virtual ~ITimestamped() = default;
};
interface IEnabled
{
	virtual bool IsEnabled() const = 0;
	virtual void SetEnabled(bool enabled) = 0;
	virtual ~IEnabled() = default;
};
interface IPrioritized
{
	virtual std::int32_t GetPriority() const = 0;
	virtual void SetPriority(std::int32_t priority) = 0;
	virtual ~IPrioritized() = default;
};
interface ICountable
{
	virtual std::int64_t GetCount() const = 0;
	virtual void SetCount(std::int64_t count) = 0;
	virtual ~ICountable() = default;
};
template<typename T>
interface ISizeable
{
	virtual const T& GetSize() const = 0;
	virtual void SetSize(const T& size) = 0;
	virtual ~ISizeable() = default;
};
interface IResettable
{
	virtual void Reset() = 0;
	virtual ~IResettable() = default;
};
interface IValidatable
{
	virtual bool IsValid() const = 0;
	virtual ~IValidatable() = default;
};
interface ILockable
{
	virtual void Lock() = 0;
	virtual void Unlock() = 0;
	virtual ~ILockable() = default;
};
interface IReferenceCounted
{
	virtual void AddRef() = 0;
	virtual void Release() = 0;
	//virtual ~IReferenceCounted() = default;

	protected:
		virtual std::intmax_t GetRefCount() const = 0;		
		virtual ~IReferenceCounted() = default;
};
interface IIterable
{
	virtual void* Begin() = 0;
	virtual void* End() = 0;
	virtual ~IIterable() = default;
};
interface IStreamable
{
	virtual void StreamIn(IRead<std::uint8_t>& reader) = 0;
	virtual void StreamOut(IWrite<std::uint8_t>& writer) const = 0;
	virtual ~IStreamable() = default;
};
interface IConfigurable
{
	virtual void Configure(const char* config) = 0;
	virtual const char* GetConfiguration() const = 0;
	virtual ~IConfigurable() = default;
};
interface ILogger
{
	virtual void LogInfo(const char* message) = 0;
	virtual void LogWarning(const char* message) = 0;
	virtual void LogError(const char* message) = 0;
	virtual ~ILogger() = default;
};

interface IBeAble
{
	virtual void BeStarted() = 0;
	virtual void BePaused() = 0;
	virtual void BeStopped() = 0;
	virtual ~IBeAble() = default;

};

interface IDone
{
	virtual bool Done() const = 0;
	virtual ~IDone() = default;

};

interface IChip : public I_IO_Object, INamed, IEnabled, ILogger, ILockable, ICountable, IBeAble, IDone,IUpdatable
{
	virtual std::vector<std::shared_ptr<IChip>> GetConnectedChips() const = 0;
	virtual void ConnectChip(const std::shared_ptr<IChip>& chip) = 0;
	virtual void DisconnectChip(const std::shared_ptr<IChip>& chip) = 0;
	virtual ~IChip() = default;
};