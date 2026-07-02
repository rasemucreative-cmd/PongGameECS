#ifndef __VIEW_HPP__
#define __VIEW_HPP__

#include "Storage.hpp"
#include "Entity.hpp"
#include "NotFilter.hpp"
#include <iterator>
#include <tuple>
#include <utility>
#include <type_traits>

template<typename Registry, bool isEntityGet = false, typename... Components>
class View{
    public:
        static constexpr bool ISENTITYGET = isEntityGet;
        using First = first_valid_t<Components ...>;

        View(Registry& registry) : registry_(registry), 
        base_(registry_.template getStorage<First>()) {
        };

        ~View() = default;

        class Iterator{
        private:
            size_t mIndex;
            View* mView;
        public:
            Iterator(View* _view, size_t _index) : 
            mView(_view), mIndex(_index){
                skipInvalid();
            }
            Iterator& operator++() { 
                ++mIndex;
                skipInvalid();
                return *this;
            }

            bool operator!=(const Iterator& other) const { return mIndex != other.mIndex; }

            bool operator==(const Iterator& other) const { return mIndex == other.mIndex; }
            
            auto operator*() const {
                Entity entity = mView->base_.entityAt(mIndex);
                return std::tuple<Entity,Components&...>(entity,
                    mView->registry_.template getStorage<Components>().get(entity)...);
            }

            void skipInvalid() {
                while (mIndex < mView->base_.size()) {
                    Entity entity = mView->base_.entityAt(mIndex);
                    if(containsAll<Components ...>(entity)){
                        break;
                    }
                    ++mIndex;
                }
            }   

            template<typename C>
            bool containsOne(Entity _entity){
                auto storage = mView->registry_.template tryGetStorage<C>();
                return storage && storage->has(_entity);
            }

            template<typename... Cs>
            bool containsAll(Entity _entity){
                return (... && containsOne<Cs>(_entity));
            }
        };

        bool isEmpty(){
            return base_.size() == 0;
        }

        Iterator begin() {
            return Iterator(this, 0);
        }
        Iterator end() {

            return Iterator(this, base_.size());
        }

    private:
        Registry& registry_;
        Storage<First>& base_;
};
#endif /* __VIEW_HPP__ */
