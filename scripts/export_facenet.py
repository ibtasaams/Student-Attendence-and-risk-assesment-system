import torch
from facenet_pytorch import InceptionResnetV1

def export_model():
    print("Loading pretrained InceptionResnetV1 (VGGFace2)...")
    model = InceptionResnetV1(pretrained='vggface2').eval()
    
    print("Tracing model with TorchScript...")
    # Create a dummy input tensor of the appropriate size (batch_size, channels, height, width)
    # FaceNet typically expects 160x160 images
    example_input = torch.rand(1, 3, 160, 160)
    
    # Trace the model
    traced_script_module = torch.jit.trace(model, example_input)
    
    # Save the traced model
    output_path = '../models/facenet.pt'
    print(f"Saving compiled model to {output_path}...")
    traced_script_module.save(output_path)
    print("Export successful!")

if __name__ == '__main__':
    # Make sure to run this script from the 'scripts/' directory.
    export_model()
