#ifndef ECS_H
#define ECS_H

#include <bitset>
#include <vector>
#include <unordered_map>
#include <typeindex>
#include <set>

const unsigned int MAX_COMPONENTS = 32;

typedef std::bitset<MAX_COMPONENTS> Signature;

struct IComponent {
    protected:
        static int nextId;
};

template <typename T>
class Component: public IComponent{
    static int GetId() {
        static auto id = nextId++;
        return id;
    }
};

class Entity {
    private:
        int id;
    
    public:
        Entity(int id): id(id) {};
        int GetId() const;
        
        bool operator ==(const Entity& other) const {
            return id == other.id;
        }

        bool operator !=(const Entity& other) const {
            return id != other.id;
        }
};

class System {
    private:
        Signature componentSig;
        std::vector<Entity> entities;

    public:
        System() = default;
        ~System() = default;

        void AddEntity(Entity e);
        void RemoveEntity(Entity e);
        std::vector<Entity> GetEntities() const;
        const Signature& GetComponentSig() const;

        template <typename T> void RequireComponent();
};

template <typename T>
void System::RequireComponent() {
    const auto cmpId = Component<T>::GetId(); 
    componentSig.set(cmpId);
}

class IPool {
    public:
        virtual ~IPool();
};

template <typename T>
class Pool: public IPool {
    private:
        std::vector<T> data;

    public:
        Pool(int size = 100) {  
            data.resize(size);
        }

        virtual ~Pool() = default;

        bool IsEmpty() const {
            return data.empty();
        }

        int GetSize() const {
            return data.size();
        }

        void Resize(int n) {
            data.resize(n);
        }

        void Clear() {
            data.clear();
        }

        void Add(T obj) {
            data.push_back(obj);
        }

        void Set(int idx, T obj) {
            data[idx] = obj;
        }

        T& Get(int idx) {
            return static_cast<T&>(data[idx]);
        }

        T& operator [](unsigned int idx) {
            return data[idx]
        }
};

class Registry {
    private:
        int numEntities = 0;
        std::vector<IPool*> componentPools;
        std::vector<Signature> entityComponentSignatures;
        std::unordered_map<std::type_index, System*> systems;

        std::set<Entity> entitiesToBeAdded;
        std::set<Entity> entitiesToBeKilled;

    public:
        Registry() = default;

        void Update();

        Entity CreateEntity();
        void AddEntityToSystem(Entity e);
        void KillEntity(Entity e);

        template <typename T, typename ...TArgs> void AddComponent(Entity e, TArgs&& ...args);
        template <typename T> void RemoveComponent(Entity e);
        template <typename T> bool HasComponent(Entity e) const;
};

template <typename T, typename ...TArgs>
void Registry::AddComponent(Entity e, TArgs&& ...args) {
    const auto compId = Component<T>::GetId();
    const auto eId = e.GetId();

    if (compId >= componentPools.size()) {
        componentPools.resize(compId + 1, nullptr);
    }

    if (!componentPools[compId]) {
        Pool<T>* newCompPool = new Pool<T>();
        componentPools[compId] = newCompPool;
    }

    Pool<T>* compPool = Pool<T>(componentPools[compId]);

    if (eId >= compPool->GetSize()) {
        compPool->Resize(numEntities)
    }

    T newComponent(std::forward<TArgs>(args)...);
    compPool->Set(eId, newComponent);
    entityComponentSignatures[eId].set(compId);
}

template <typename T>
void Registry::RemoveComponent(Entity e) {
    const auto compId = Component<T>::GetId();
    const auto eId = e.GetId();

    entityComponentSignatures[eId].set(compId, false);
}

template <typename T>
bool Registry::HasComponent(Entity e) const {
    const auto compId = Component<T>::GetId();
    const auto eId = e.GetId();

    return entityComponentSignatures[eId].test(compId)
}

#endif