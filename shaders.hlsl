SamplerState LinearSampler : register(s0);

//
// helper functions
//

static uint PackToBGR(float3 Color)
{
	const uint3 Pack = { 1, 1 << 8, 1 << 16 };
	return dot(uint3(saturate(Color.bgr) * 255 + 0.5), Pack);
}

//
// resizer
//

Texture2D<float3> ResizeIn  : register(t0);
RWTexture2D<uint> ResizeOut : register(u0);

static float ResizeFilter(float x)
{
	// https://en.wikipedia.org/wiki/Mitchell%E2%80%93Netravali_filters
	// with B=C=1/3

	x = abs(x);

	if (x < 1.0)
	{
		float x2 = x * x;
		float x3 = x * x2;
		x = (21 * x3 - 36 * x2 + 16) / 18;
	}
	else if (x < 2.0)
	{
		float x2 = x * x;
		float x3 = x * x2;
		x = (-7 * x3 + 36 * x2 - 60 * x + 32) / 18;
	}
	else
	{
		x = 0.0;
	}

	return x;
}

cbuffer ResizeContent : register(b1) { int2 ContentSize; };

static float3 ResizePass(int2 OutputPos, int2 Direction)
{
	int2 InSize, OutSize;
	ResizeIn.GetDimensions(InSize.x, InSize.y);
	ResizeOut.GetDimensions(OutSize.x, OutSize.y);

	int2 ActiveSize = ContentSize * Direction + OutSize * Direction.yx;
	OutputPos -= (OutSize - ActiveSize) >> 1;
	if (any(OutputPos < 0) || any(OutputPos >= ActiveSize)) return 0;
	float2 Scale = float2(ActiveSize) / InSize;
	float2 Size = 2.0 / Scale;

	float2 Center = float2(OutputPos) + 0.5;

	float2 InputPos = Center / Scale;
	int2 StartPos = clamp(int2(InputPos - Size + 0.5), 0, InSize - 1);
	int2 EndPos = clamp(int2(InputPos + Size + 0.5), 0, InSize - 1);

	// Start & End values are calculated so ResizeFilter(Offset) in loop below for Start-1 and End+1 values is 0
	float Start = dot(Direction, StartPos) + 0.5;
	float End = dot(Direction, EndPos) + 0.5;
	int2 Pos = StartPos * Direction.xy + int2(InputPos - 0.5) * Direction.yx;

	float WeightSum = 0;
	float3 ColorSum = 0;

	for (float Index = Start; Index < End; Index += 1.0)
	{
		float Offset = dot(Direction, Center - Index * Direction * Scale);
		float Weight = ResizeFilter(Offset);

		ColorSum += Weight * ResizeIn[Pos];
		WeightSum += Weight;
		Pos += Direction;
	}

	return ColorSum / WeightSum;
}

// horizontal & vertical passes

[numthreads(16, 16, 1)]
void ResizePassH(uint3 OutputPos: SV_DispatchThreadID)
{
	ResizeOut[OutputPos.xy] = PackToBGR(ResizePass(OutputPos.xy, int2(1, 0)));
}

[numthreads(16, 16, 1)]
void ResizePassV(uint3 OutputPos: SV_DispatchThreadID)
{
	ResizeOut[OutputPos.xy] = PackToBGR(ResizePass(OutputPos.xy, int2(0, 1)));
}

// RGB -> YUV converter
//

Texture2D<float3>  ConvertIn   : register(t0);


RWTexture2D<unorm float>  ConvertOutY  : register(u0);
RWTexture2D<unorm float2> ConvertOutUV : register(u1);

cbuffer ConvertMatrix : register(b0)
{
	row_major float3x3 RGB_To_YUV;
	row_major float3x3 YUV_To_RGB;
}

// adjustments for "TV" limited range YUV
// Y  = [ 0.0, +1.0] -> [16, 16+219]
// UV = [-0.5, +0.5] -> [16, 16+224]
static const float RANGE_Y  = 219.0 / 255.0;
static const float RANGE_UV = 224.0 / 255.0;
static const float OFFSET_Y = 16.0 / 255.0;
static const float OFFSET_UV = 0.5 / 255.0 + 0.5; // // NV12 cannot be snorm, add 0.5 to output unorm




static float RgbToY(float3 Color)
{
	return dot(RGB_To_YUV[0], Color);
}

static float2 RgbToUV(float3 Color)
{
	return mul(RGB_To_YUV, Color).yz;
}

[numthreads(16, 16, 1)]
void ConvertSinglePass(uint3 OutputPos: SV_DispatchThreadID)
{
	// OutputPos is ConvertOutUV dimensions (so half of input image)
	uint4 Pos4 = OutputPos.xyxy * 2 + uint4(0, 0, 1, 1);

	float2 InSize;
	ConvertIn.GetDimensions(InSize.x, InSize.y);

	// bilinear interpolation of RGB color input
	// this uses horizontally co-sited & vertically centered locations of chroma values
	float2 ColorPos = float2(Pos4.xy) / InSize;
	float3 Color0 = ConvertIn.SampleLevel(LinearSampler, ColorPos, 0, int2(0, 1));
	float3 Color1 = ConvertIn.SampleLevel(LinearSampler, ColorPos, 0, int2(1, 1));
	float3 Color = lerp(Color0, Color1, 0.5);

	// convert to YUV & store chroma values
	ConvertOutUV[OutputPos.xy] = RgbToUV(Color) * RANGE_UV + OFFSET_UV;

	// load RGB colors from exact pixel locations, convert & store Y value
	ConvertOutY[Pos4.xy] = RgbToY(ConvertIn[Pos4.xy]) * RANGE_Y + OFFSET_Y;
	ConvertOutY[Pos4.zy] = RgbToY(ConvertIn[Pos4.zy]) * RANGE_Y + OFFSET_Y;
	ConvertOutY[Pos4.xw] = RgbToY(ConvertIn[Pos4.xw]) * RANGE_Y + OFFSET_Y;
	ConvertOutY[Pos4.zw] = RgbToY(ConvertIn[Pos4.zw]) * RANGE_Y + OFFSET_Y;
}
