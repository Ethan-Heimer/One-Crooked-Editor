#pragma once

#include "requestbus.hpp"
#include "resultbatch.hpp"
#include "runtimeevents.hpp"
#include "systemterminatereasons.hpp"
#include "systemtypes.hpp"
#include <expected>
#include <utility>

namespace CrookedEditor::API{
    class ISystem{
        public:
            ISystem() : SID(NoSID), requestBus(nullptr){}
            ISystem(SystemID SID, Events::RequestBus* requestBus) 
                : SID(SID), requestBus(requestBus){};

            virtual ~ISystem(){}

            virtual void Start() = 0;
            virtual bool Update() = 0;
            virtual void Stop(SystemTerminateReasons reason) = 0;

            virtual std::shared_ptr<ISystem> Instanciate(SystemID SID, 
                    Events::RequestBus* requestBus) const = 0;

            bool IsExecutable() const {
                return SID != NoSID || requestBus != nullptr;
            }

            SystemID GetSID() const {
                return SID;
            }

            bool IsAsleep(){
                return isAsleep;
            }

            void Sleep(){
                isAsleep = true;
            }

            void Wake(){
                isAsleep = false;
            }

        protected:
            SystemID SID;
            Events::RequestBus* requestBus;

            bool isAsleep = false;

            template<Events::IsRequest Request>
            auto AddRequest() -> Request::request_return_type{
                if(!requestBus)
                    return std::unexpected<std::string>{"System Uninitialized."};
                
                return requestBus->AddRequest<Request>();
            }

            template<Events::IsEvent Request, typename Call>
            auto AddRequest(Call&& callback) -> Request::request_return_type{
                if(!requestBus)
                    return std::unexpected<std::string>{"System Uninitialized."};
                
                return requestBus->AddRequest<Request>(std::forward<Call>(callback));
            }

            template <Events::IsRequest Request, typename... Args>
            auto SendRequest(Args&&... args) -> Request::request_return_type{
                if(!requestBus)
                    return std::unexpected<std::string>{"System Uninitialized."};

                return requestBus->SendRequest<Request>(std::forward<Args>(args)...);
            }

            template<Events::IsEvent Request, typename Call>
            auto ListenForEvent(Call&& callback) -> Request::request_return_type{
                if(!requestBus)
                    return std::unexpected<std::string>{"System Uninitialized."};

                return requestBus->ListenForEvent<Request>(std::forward<Call>(callback));
            }

            template<Events::IsEvent Request, typename Call>
            auto RemoveEventListener(Call&& callback) -> Request::request_return_type{
                if(!requestBus)
                    return std::unexpected<std::string>{"System Uninitialized."};

                return requestBus->RemoveEventListener<Request>(std::forward<Call>(callback));
            }

            template<Events::IsEvent Request>
            auto RemoveRequest() -> Request::request_return_type{
                if(!requestBus)
                    return std::unexpected<std::string>{"System Uninitialized."};
           
                return requestBus->RemoveRequest<Request>();
            }

            void LogBatch(Events::ResultBatch& batch){
                if(!requestBus)
                    return;

                batch.Log<API::RuntimeLog>(*requestBus);
            }
    };
}
