#ifndef TESTANIMATIONMANAGER_H
#define TESTANIMATIONMANAGER_H

#include <QObject>
#include "AnimationState.h"

class AnimationManager;

/// @brief AnimationManager单元测试，验证状态机转换逻辑
class TestAnimationManager : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    void testInitialState();
    void testValidTransitions();
    void testInvalidTransitions();
    void testStateNames();

private:
    AnimationManager *m_manager;
};

#endif // TESTANIMATIONMANAGER_H
