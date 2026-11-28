#pragma once
#include "Handler.h"
#include "GameMediator.h"

class GameFacade {
private:
    GameMediator mediator;
    Handler* firstHandler = nullptr;

public:
    GameFacade(GameField& f, Base& mb, Base& eb, YourArmyFactory& mf, EnemiesFactory& ef)
        : mediator(f, mb, eb, mf, ef)
    {
        Handler* h1 = new CreateHandler();
        Handler* h2 = new MoveHandler();
        Handler* h3 = new AttackHandler();
        Handler* h4 = new BuildHandler();
        Handler* h5 = new StatsHandler();
        Handler* h6 = new EndTurnHandler();
        Handler* h7 = new HelpHandler();

        h1->setNext(h2);
        h2->setNext(h3);
        h3->setNext(h4);
        h4->setNext(h5);
        h5->setNext(h6);
        h6->setNext(h7);

        firstHandler = h1;
    }

    bool getIsBlueTurn() const {
        return mediator.getIsBlueTurn();
    }

    void setFieldStartY(int y) {
        mediator.setFieldStartY(y);
    }

    void processInput(const std::string& input) {
        if (firstHandler) {
            firstHandler->handle(input, mediator);
        }
    }
};