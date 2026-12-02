
#include "physics.h"
#include "renderer.h"
#include <box2d/box2d.h>
#include <algorithm>

namespace Engine {

    //Physics
    PhysicsWorld::PhysicsWorld(float gravityX, float gravityY) {
        b2WorldDef worldDef = b2DefaultWorldDef();
        worldDef.gravity = b2Vec2{ gravityX, gravityY };
        handle = b2StoreWorldId(b2CreateWorld(&worldDef));
    }

    PhysicsWorld::~PhysicsWorld() {
        b2WorldId worldId = b2LoadWorldId(handle);
        if (b2World_IsValid(worldId)) {
            b2DestroyWorld(worldId);
        }
    }

    void PhysicsWorld::Update(float deltaTime) {
        accumulator += std::min(deltaTime, MaxFrameTime);

        while (accumulator >= TimeStep) {
            b2World_Step(b2LoadWorldId(handle), TimeStep, SubStepCount);
            accumulator -= TimeStep;
        }
    }

    void PhysicsWorld::CreateBorder(float width, float height) {
        b2WorldId worldId = b2LoadWorldId(handle);
		const float t = 50.0f; // Border thickness 

        auto makeWall = [&](float cx, float cy, float w, float h) {
            b2BodyDef bodyDef = b2DefaultBodyDef();
            bodyDef.type = b2_staticBody;
            bodyDef.position = b2Vec2{ Units::toMeters(cx), -Units::toMeters(cy) };
            b2BodyId id = b2CreateBody(worldId, &bodyDef);

            b2Polygon box = b2MakeBox(Units::toMeters(w) / 2.0f, Units::toMeters(h) / 2.0f);
            b2ShapeDef shapeDef = b2DefaultShapeDef();
            shapeDef.filter.categoryBits = Layer::Border;
            shapeDef.filter.maskBits = Layer::All;
            b2CreatePolygonShape(id, &shapeDef, &box);
            };

        makeWall(width / 2.0f, -t / 2.0f, width + 2 * t, t);          
        makeWall(width / 2.0f, height + t / 2.0f, width + 2 * t, t);  
        makeWall(-t / 2.0f, height / 2.0f, t, height);                
        makeWall(width + t / 2.0f, height / 2.0f, t, height);         
    }

    Body::Body(PhysicsWorld& world, const BodyDesc& desc) {
        b2BodyDef bodyDef = b2DefaultBodyDef();

        switch (desc.type) {
        case BodyType::Static:    bodyDef.type = b2_staticBody;    break;
        case BodyType::Kinematic: bodyDef.type = b2_kinematicBody; break;
        case BodyType::Dynamic:   bodyDef.type = b2_dynamicBody;   break;
        }

        bodyDef.position = b2Vec2{ Units::toMeters(desc.x), -Units::toMeters(desc.y) };
        bodyDef.motionLocks.angularZ = desc.fixedRotation;
        bodyDef.isBullet = desc.isBullet;
        bodyDef.userData = desc.userData;

        b2BodyId bodyId = b2CreateBody(b2LoadWorldId(world.GetHandle()), &bodyDef);

        handle = b2StoreBodyId(bodyId);

        ShapeDesc mainShape;
        mainShape.width = desc.width;
        mainShape.height = desc.height;
        mainShape.density = desc.density;
        mainShape.layer = desc.layer;
        mainShape.collidesWith = desc.collidesWith;
        AddShape(mainShape);
    }

    Body::~Body() {
        b2BodyId bodyId = b2LoadBodyId(handle);
        if (b2Body_IsValid(bodyId)) {
            b2DestroyBody(bodyId);
        }
    }

    void Body::SetUserData(void* userData) {
        b2Body_SetUserData(b2LoadBodyId(handle), userData);
    }

    void Body::DebugDraw(Renderer& renderer, Color color) const {
        b2BodyId bodyId = b2LoadBodyId(handle);
        if (!b2Body_IsValid(bodyId) || !b2Body_IsEnabled(bodyId)) return;

        const b2Transform transform = b2Body_GetTransform(bodyId);

        int shapeCount = b2Body_GetShapeCount(bodyId);
        if (shapeCount <= 0) return;

        std::vector<b2ShapeId> shapes(shapeCount);
        shapeCount = b2Body_GetShapes(bodyId, shapes.data(), shapeCount);

        for (int i = 0; i < shapeCount; ++i) {
            if (b2Shape_GetType(shapes[i]) != b2_polygonShape) continue;

            const b2Polygon poly = b2Shape_GetPolygon(shapes[i]);

            std::vector<Vec2> points;
            for (int v = 0; v < poly.count; ++v) {
                const b2Vec2 w = b2TransformPoint(transform, poly.vertices[v]);
                points.push_back(Vec2{ Units::toPixels(w.x), -Units::toPixels(w.y) });
            }

            Color shapeColor;

            if (b2Shape_IsSensor(shapes[i])) {
                shapeColor = Color(255, 255, 0); 
            }
            else {
                shapeColor = color; 
            }

            renderer.DrawDebugPolygon(
                points.data(),
                static_cast<int>(points.size()),
                shapeColor
            );
            
        }
    }

    void Body::AddSensor(float width, float height, uint64_t layer, uint64_t detects, float offsetX, float offsetY) {
        ShapeDesc desc;
        desc.width = width;
        desc.height = height;
        desc.offsetX = offsetX;
        desc.offsetY = offsetY;
        desc.density = 0.0f;
        desc.isSensor = true;
        desc.layer = layer;
        desc.collidesWith = detects;
        AddShape(desc);
    }

    void Body::AddShape(const ShapeDesc& desc) {
        b2BodyId bodyId = b2LoadBodyId(handle);
        if (!b2Body_IsValid(bodyId)) return;

        b2Polygon box = b2MakeOffsetBox(
            Units::toMeters(desc.width) / 2.0f,
            Units::toMeters(desc.height) / 2.0f,
            b2Vec2{ Units::toMeters(desc.offsetX), -Units::toMeters(desc.offsetY) },
            b2MakeRot(0.0f));

        b2ShapeDef shapeDef = b2DefaultShapeDef();
        shapeDef.filter.categoryBits = desc.layer;
        shapeDef.filter.maskBits = desc.collidesWith;
        shapeDef.density = desc.density;
        shapeDef.isSensor = desc.isSensor;
        shapeDef.enableSensorEvents = true;

        b2CreatePolygonShape(bodyId, &shapeDef, &box);
    }

    void Body::SetCollidesWith(uint64_t mask) {
        b2BodyId bodyId = b2LoadBodyId(handle);
        if (!b2Body_IsValid(bodyId)) return;

        int shapeCount = b2Body_GetShapeCount(bodyId);
        if (shapeCount <= 0) return;

        std::vector<b2ShapeId> shapes(shapeCount);
        int count = b2Body_GetShapes(bodyId, shapes.data(), shapeCount);

        for (int i = 0; i < count; ++i) {
            if (b2Shape_IsSensor(shapes[i])) continue;  

            b2Filter filter = b2Shape_GetFilter(shapes[i]);
            filter.maskBits = mask;
            b2Shape_SetFilter(shapes[i], filter);
        }
    }

    std::vector<void*> Body::GetContacts(uint64_t layerMask) const {
        std::vector<void*> result;
        b2BodyId bodyId = b2LoadBodyId(handle);
        if (!b2Body_IsValid(bodyId)) return result;

        int capacity = b2Body_GetContactCapacity(bodyId);
        if (capacity <= 0) return result;

        std::vector<b2ContactData> contacts(capacity);
        int count = b2Body_GetContactData(bodyId, contacts.data(), capacity);

        for (int i = 0; i < count; ++i) {
            b2ShapeId other = B2_ID_EQUALS(b2Shape_GetBody(contacts[i].shapeIdA), bodyId)
                ? contacts[i].shapeIdB
                : contacts[i].shapeIdA;

            if (b2Shape_GetFilter(other).categoryBits & layerMask) {
                result.push_back(b2Body_GetUserData(b2Shape_GetBody(other)));
            }
        }
        return result;
    }

    std::vector<void*> Body::GetSensorOverlaps(uint64_t layerMask) const {
        std::vector<void*> result;
        b2BodyId bodyId = b2LoadBodyId(handle);
        if (!b2Body_IsValid(bodyId)) return result;

        int shapeCount = b2Body_GetShapeCount(bodyId);
        if (shapeCount <= 0) return result;

        std::vector<b2ShapeId> shapes(shapeCount);
        int count = b2Body_GetShapes(bodyId, shapes.data(), shapeCount);

        for (int i = 0; i < count; ++i) {
            if (!b2Shape_IsSensor(shapes[i])) continue;   

            int capacity = b2Shape_GetSensorCapacity(shapes[i]);
            if (capacity <= 0) continue;

            std::vector<b2ShapeId> overlaps(capacity);
            int n = b2Shape_GetSensorData(shapes[i], overlaps.data(), capacity);

            for (int j = 0; j < n; ++j) {
                if (!b2Shape_IsValid(overlaps[j])) continue;

                if (b2Shape_GetFilter(overlaps[j]).categoryBits & layerMask) {
                    void* obj = b2Body_GetUserData(b2Shape_GetBody(overlaps[j]));
                    if (std::find(result.begin(), result.end(), obj) == result.end()) {
                        result.push_back(obj);
                    }
                }
            }
        }
        return result;
    }

    bool Body::IsSensing(uint64_t layerMask) const {
        return !GetSensorOverlaps(layerMask).empty();
    }

    bool Body::IsTouching(uint64_t layerMask) const {
        return !GetContacts(layerMask).empty();
    }

    float Body::GetRotation() const {
        return -b2Rot_GetAngle(b2Body_GetRotation(b2LoadBodyId(handle))) * 180.0f / 3.14159265f;
    }

    void Body::SetActive(bool active) {
        b2BodyId bodyId = b2LoadBodyId(handle);
        if (!b2Body_IsValid(bodyId)) return;

        if (active) b2Body_Enable(bodyId);
        else        b2Body_Disable(bodyId);
    }

    void Body::SetVelocity(float vx, float vy) {
        b2Body_SetLinearVelocity(b2LoadBodyId(handle), b2Vec2{ Units::toMeters(vx), -Units::toMeters(vy) });
    }

    void Body::SetPosition(float x, float y) {
        b2BodyId bodyId = b2LoadBodyId(handle);
        if (!b2Body_IsValid(bodyId)) return;

        b2Body_SetTransform(
            bodyId,
            b2Vec2{ Units::toMeters(x), -Units::toMeters(y) },
            b2Body_GetRotation(bodyId));
    }

    float Body::GetX() const {
        return Units::toPixels(b2Body_GetPosition(b2LoadBodyId(handle)).x);
    }

    float Body::GetY() const {
        return -Units::toPixels(b2Body_GetPosition(b2LoadBodyId(handle)).y);
    }

}