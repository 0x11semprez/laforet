import { useState, useEffect } from "react";
import * as Juce from "@juce-framework/webview";
import "./App.css";

const controlParameterIndexAnnotation = "controlparameterindex";

function GainSlider() {
  const sliderState = Juce.getSliderState("gainSlider");

  const [value, setValue] = useState(sliderState.getNormalisedValue());
  const [properties, setProperties] = useState(sliderState.properties);

  useEffect(() => {
    const valueId = sliderState.valueChangedEvent.addListener(() => {
      setValue(sliderState.getNormalisedValue());
    });
    const propsId = sliderState.propertiesChangedEvent.addListener(() => {
      setProperties(sliderState.properties);
    });

    return () => {
      sliderState.valueChangedEvent.removeListener(valueId);
      sliderState.propertiesChangedEvent.removeListener(propsId);
    };
  });

  const handleInput = (e: React.ChangeEvent<HTMLInputElement>) => {
    const newValue = parseFloat(e.target.value);
    sliderState.setNormalisedValue(newValue);
    setValue(newValue);
  };

  const handleMouseDown = () => {
    sliderState.sliderDragStarted();
  };

  const handleMouseUp = () => {
    sliderState.sliderDragEnded();
  };

  return (
    <div
      className="gain-control"
      {...{ [controlParameterIndexAnnotation]: properties.parameterIndex }}
    >
      <label className="gain-label">{properties.name}</label>
      <input
        type="range"
        className="gain-slider"
        min={0}
        max={1}
        step={1 / Math.max(properties.numSteps - 1, 1)}
        value={value}
        onChange={handleInput}
        onMouseDown={handleMouseDown}
        onMouseUp={handleMouseUp}
        // @ts-expect-error non-standard attribute for vertical slider
        orient="vertical"
      />
      <span className="gain-value">
        {sliderState.getScaledValue().toFixed(1)} {properties.label}
      </span>
    </div>
  );
}

function App() {
  useEffect(() => {
    const updater = new Juce.ControlParameterIndexUpdater(
      controlParameterIndexAnnotation,
    );

    const handleMouseMove = (event: MouseEvent) => {
      updater.handleMouseMove(event);
    };

    document.addEventListener("mousemove", handleMouseMove);
    return () => document.removeEventListener("mousemove", handleMouseMove);
  }, []);

  return (
    <div className="plugin-container">
      <h1 className="plugin-title">laforet</h1>
      <GainSlider />
    </div>
  );
}

export default App;
