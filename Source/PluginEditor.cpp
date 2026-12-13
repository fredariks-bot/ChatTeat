#include "PluginEditor.h"
namespace{const juce::Colour bg(0xff101416),panel(0xff1a2022),gold(0xffe6b866),cyan(0xff48e3e5),muted(0xff93a2a3);}
FeedbackAudioProcessorEditor::FeedbackAudioProcessorEditor(FeedbackAudioProcessor&p):AudioProcessorEditor(&p),proc(p){
 setLookAndFeel(&laf);laf.setColour(juce::Slider::rotarySliderFillColourId,cyan);laf.setColour(juce::Slider::rotarySliderOutlineColourId,juce::Colour(0xff344447));laf.setColour(juce::Slider::thumbColourId,gold);laf.setColour(juce::Slider::textBoxTextColourId,gold);laf.setColour(juce::Slider::textBoxBackgroundColourId,bg);
 style(threshold," dB");style(ratio,":1");style(attack," ms");style(release," ms");style(makeup," dB");style(mix," %");
 title.setText("F E E D B A C K",juce::dontSendNotification);title.setFont(juce::Font(juce::FontOptions(30,juce::Font::bold)));title.setColour(juce::Label::textColourId,gold);addAndMakeVisible(title);
 subtitle.setText("STEREO COMPRESSOR   /   KFR AUDIO",juce::dontSendNotification);subtitle.setFont(juce::Font(juce::FontOptions(10)));subtitle.setColour(juce::Label::textColourId,muted);addAndMakeVisible(subtitle);
 auto tb=[this](juce::ToggleButton&b,const juce::String&s){b.setButtonText(s);b.setColour(juce::ToggleButton::textColourId,gold);addAndMakeVisible(b);};
 tb(feedback,"FEEDBACK");tb(autoRelease,"AUTO RELEASE");tb(color,"COLOR");tb(softClip,"SOFT CLIP");
 oversampling.addItem("OFF",1);oversampling.addItem("2x",2);oversampling.addItem("4x",3);oversampling.setColour(juce::ComboBox::backgroundColourId,panel);oversampling.setColour(juce::ComboBox::textColourId,gold);addAndMakeVisible(oversampling);
 auto&v=p.parameters;fa=std::make_unique<BA>(v,"feedback",feedback);ara=std::make_unique<BA>(v,"autoRelease",autoRelease);ca=std::make_unique<BA>(v,"color",color);sca=std::make_unique<BA>(v,"softClip",softClip);osa=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(v,"oversampling",oversampling);
 ta=std::make_unique<SA>(v,"threshold",threshold);ra=std::make_unique<SA>(v,"ratio",ratio);aa=std::make_unique<SA>(v,"attack",attack);relA=std::make_unique<SA>(v,"release",release);ma=std::make_unique<SA>(v,"makeup",makeup);mi=std::make_unique<SA>(v,"mix",mix);
 setSize(980,600);startTimerHz(15);
}
FeedbackAudioProcessorEditor::~FeedbackAudioProcessorEditor(){setLookAndFeel(nullptr);}
void FeedbackAudioProcessorEditor::style(juce::Slider&s,const juce::String&u){s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);s.setTextBoxStyle(juce::Slider::TextBoxBelow,false,82,20);s.setTextValueSuffix(u);addAndMakeVisible(s);}
void FeedbackAudioProcessorEditor::paint(juce::Graphics&g){
 g.fillAll(bg);auto b=getLocalBounds().toFloat();g.setGradientFill(juce::ColourGradient(juce::Colour(0xff252b2c),0,0,bg,0,float(getHeight()),false));g.fillRoundedRectangle(b.reduced(3),12);g.setColour(gold);g.drawRoundedRectangle(b.reduced(3),12,1);
 g.setColour(gold.withAlpha(.8f));g.drawLine(20,82,float(getWidth()-20),82,1);g.setColour(panel);g.fillRoundedRectangle(20,98,float(getWidth()-40),220,10);g.setColour(juce::Colour(0xff344345));g.drawRoundedRectangle(20,98,float(getWidth()-40),220,10,1);
 juce::Rectangle<float> gr(36,166,float(getWidth()-72),133);g.setColour(juce::Colour(0xff293638));for(int i=1;i<8;++i)g.drawVerticalLine(int(gr.getX()+gr.getWidth()*i/8),gr.getY(),gr.getBottom());for(int i=1;i<4;++i)g.drawHorizontalLine(int(gr.getY()+gr.getHeight()*i/4),gr.getX(),gr.getRight());
 g.setColour(muted);g.setFont(12);g.drawText("DYNAMIC RESPONSE",36,110,220,22,juce::Justification::centredLeft);g.setColour(gold);g.drawText("GAIN REDUCTION",getWidth()-210,110,170,22,juce::Justification::centredRight);
 juce::Path curve;curve.startNewSubPath(gr.getX(),gr.getBottom());for(int i=0;i<=100;++i){float x=i/100.f,y=1.f-(x<.36f?x*.15f:.054f+(x-.36f)*.82f);curve.lineTo(gr.getX()+x*gr.getWidth(),gr.getY()+y*gr.getHeight());}g.setColour(gold);g.strokePath(curve,juce::PathStrokeType(2));
 auto meter=[&](float x,float value,juce::Colour c,const juce::String&label){juce::Rectangle<float> r(x,140,17,28);g.setColour(juce::Colour(0xff080b0c));g.fillRoundedRectangle(r,4);g.setColour(c);g.fillRoundedRectangle(r.withTop(r.getBottom()-r.getHeight()*juce::jlimit(0.f,1.f,value)),4);g.setColour(muted);g.setFont(10);g.drawText(label,int(x-8),171,34,14,juce::Justification::centred);};
 meter(float(getWidth()-140),proc.inputPeak.load(),cyan,"IN");meter(float(getWidth()-105),proc.outputPeak.load(),gold,"OUT");
 g.setColour(gold.withAlpha(.7f));g.drawLine(20,520,float(getWidth()-20),520,1);g.setColour(muted);g.setFont(11);g.drawText("GR  "+juce::String(proc.gainReductionDb.load(),1)+" dB",getWidth()-180,555,150,18,juce::Justification::centredRight);
}
void FeedbackAudioProcessorEditor::resized(){title.setBounds(30,15,420,42);subtitle.setBounds(32,54,400,18);int m=30,g=12,w=(getWidth()-2*m-5*g)/6;juce::Slider*s[]={&threshold,&ratio,&attack,&release,&makeup,&mix};for(int i=0;i<6;++i)s[i]->setBounds(m+i*(w+g),352,w,160);feedback.setBounds(28,535,135,34);autoRelease.setBounds(175,535,155,34);color.setBounds(365,535,90,34);softClip.setBounds(475,535,115,34);oversampling.setBounds(690,538,100,28);}
void FeedbackAudioProcessorEditor::timerCallback(){repaint();}