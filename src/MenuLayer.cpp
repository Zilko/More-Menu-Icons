#include "MenuLayer.hpp"
#include "MenuGameLayer.hpp"

bool ProMenuLayer::init() {
    if (!MenuLayer::init()) return false;

    if (Mod::get()->getSettingValue<bool>("hide-slider")) return true;

    auto menu = this->getChildByID("top-right-menu");

    if (!menu) {
        return true;
    }

    auto container = CCNode::create();
    container->setID("container"_spr);
    container->setLayout(
        SimpleAxisLayout::create(Axis::Column)
            ->setGap(2.f)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
    );

    menu->addChild(container);

    auto slider = SliderNode::create([this](SliderNode*, float value) {
        int fap = static_cast<int>(value * 100.f);
        Mod::get()->setSettingValue("icons", fap);

        static_cast<ProMenuGameLayer*>(m_menuGameLayer)->updateTargetPlayers();
    });
    slider->setMin(0.f);
    slider->setMax(1.f);
    slider->setScale(0.525f);

    container->addChild(slider);
    
    auto lbl = Label::create("Menu Icons", "goldFont.fnt");
    lbl->setScale(0.425f);
    
    container->addChild(lbl);

    int icons = Mod::get()->getSettingValue<int64_t>("icons");
    slider->setValue(std::clamp(icons, 0, 100) / 100.f);

    container->updateLayout();
    menu->updateLayout();

    menu->setZOrder(2); 
    
    return true;
};